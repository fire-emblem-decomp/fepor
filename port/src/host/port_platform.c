// what windows and linux do differently, see include/game/port_platform.h
#ifndef _WIN32
// pthread_getattr_np, for the sanitizer build
#define _GNU_SOURCE
#endif
#include "game/port_platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fepor_platform_config(AuroraConfig *CONFIG) {
#ifndef _WIN32
  // a machine without a gpu, such as the test server, draws with mesa's cpu vulkan driver
  CONFIG->allowCpuAdapter = true;
#endif
  const char *BACKEND = getenv("FEPOR_TEST_BACKEND");
  if (BACKEND && strcmp(BACKEND, "null") == 0) {
    CONFIG->desiredBackend = BACKEND_NULL;
  }
}

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void fepor_restart_process(const char *CODE) {
  STARTUPINFOW START = {0};
  PROCESS_INFORMATION PROCESS = {0};
  START.cb = sizeof(START);
  fflush(NULL);
  SetEnvironmentVariableA("FEPOR_RESET_CODE", CODE);
  if (CreateProcessW(NULL, GetCommandLineW(), NULL, NULL, TRUE, 0, NULL, NULL, &START, &PROCESS)) {
    CloseHandle(PROCESS.hThread);
    CloseHandle(PROCESS.hProcess);
  }
  // no destructors, the other threads are still inside the game
  TerminateProcess(GetCurrentProcess(), 0);
}

void fepor_end_process(int STATUS) {
  fflush(NULL);
  TerminateProcess(GetCurrentProcess(), (UINT)STATUS);
}

struct FeporFiber {
  void *HANDLE_;
  void (*ENTRY)(void *);
  void *ARG;
};

static FeporFiber MAIN_FIBER;
static FeporFiber *CURRENT;

static void WINAPI run_fiber(void *ARG) {
  FeporFiber *FIBER = ARG;
  FIBER->ENTRY(FIBER->ARG);
  fputs("fepor: retrace thread returned unexpectedly\n", stderr);
  abort();
}

FeporFiber *fepor_fiber_from_thread(void) {
  MAIN_FIBER.HANDLE_ = ConvertThreadToFiberEx(NULL, FIBER_FLAG_FLOAT_SWITCH);
  if (!MAIN_FIBER.HANDLE_) {
    return NULL;
  }
  CURRENT = &MAIN_FIBER;
  return &MAIN_FIBER;
}

FeporFiber *fepor_fiber_create(void (*ENTRY)(void *), void *ARG) {
  FeporFiber *FIBER = calloc(1, sizeof(*FIBER));
  if (!FIBER) {
    return NULL;
  }
  FIBER->ENTRY = ENTRY;
  FIBER->ARG = ARG;
  FIBER->HANDLE_ = CreateFiberEx(0, 0, FIBER_FLAG_FLOAT_SWITCH, run_fiber, FIBER);
  if (!FIBER->HANDLE_) {
    free(FIBER);
    return NULL;
  }
  return FIBER;
}

FeporFiber *fepor_fiber_current(void) {
  return CURRENT;
}

void fepor_fiber_switch(FeporFiber *TO) {
  CURRENT = TO;
  SwitchToFiber(TO->HANDLE_);
}

void fepor_fiber_delete(FeporFiber *FIBER) {
  DeleteFiber(FIBER->HANDLE_);
  free(FIBER);
}

void fepor_fiber_to_thread(void) {
  ConvertFiberToThread();
  CURRENT = NULL;
}

#else

#include <dirent.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>

// the address sanitizer build has to know which stack a switch moves to
#ifdef __SANITIZE_ADDRESS__
#include <pthread.h>
#include <sanitizer/common_interface_defs.h>
#define SWITCH_START(SAVE, FIBER) __sanitizer_start_switch_fiber(SAVE, (FIBER)->BOTTOM, (FIBER)->BYTES)
#define SWITCH_FINISH(SAVE) __sanitizer_finish_switch_fiber(SAVE, NULL, NULL)
#else
#define SWITCH_START(SAVE, FIBER) ((void)(SAVE))
#define SWITCH_FINISH(SAVE) ((void)(SAVE))
#endif

void fepor_restart_process(const char *CODE) {
  static char LINE[64 * 1024];
  char *ARGS[256];
  int COUNT = 0;
  fflush(NULL);
  setenv("FEPOR_RESET_CODE", CODE, 1);
  const int FILE_ = open("/proc/self/cmdline", O_RDONLY);
  const ssize_t SIZE = FILE_ >= 0 ? read(FILE_, LINE, sizeof(LINE) - 1) : 0;
  for (ssize_t i = 0; i < SIZE && COUNT < 255; i += (ssize_t)strlen(LINE + i) + 1) {
    ARGS[COUNT++] = LINE + i;
  }
  ARGS[COUNT] = NULL;
  // the new program keeps only the standard streams
  DIR *OPEN = opendir("/proc/self/fd");
  if (OPEN) {
    for (const struct dirent *ENTRY = readdir(OPEN); ENTRY; ENTRY = readdir(OPEN)) {
      const int NUMBER = atoi(ENTRY->d_name);
      if (NUMBER > 2) fcntl(NUMBER, F_SETFD, FD_CLOEXEC);
    }
  }
  if (COUNT > 0) execv("/proc/self/exe", ARGS);
  _exit(1);
}

void fepor_end_process(int STATUS) {
  fflush(NULL);
  _exit(STATUS);
}

// pages of guard below each stack, and the stack itself
#define GUARD_BYTES (64 * 1024)
#define STACK_BYTES (8 * 1024 * 1024)

struct FeporFiber {
  ucontext_t CONTEXT;
  void *MAP;
  const void *BOTTOM;
  size_t BYTES;
  void (*ENTRY)(void *);
  void *ARG;
};

static FeporFiber MAIN_FIBER;
static FeporFiber *CURRENT;

// every switch goes through fepor_fiber_switch, so CURRENT names the fiber that is starting
static void run_fiber(void) {
  FeporFiber *FIBER = CURRENT;
  SWITCH_FINISH(NULL);
  FIBER->ENTRY(FIBER->ARG);
  fputs("fepor: retrace thread returned unexpectedly\n", stderr);
  abort();
}

FeporFiber *fepor_fiber_from_thread(void) {
#ifdef __SANITIZE_ADDRESS__
  pthread_attr_t ATTR;
  void *STACK = NULL;
  pthread_getattr_np(pthread_self(), &ATTR);
  pthread_attr_getstack(&ATTR, &STACK, &MAIN_FIBER.BYTES);
  pthread_attr_destroy(&ATTR);
  MAIN_FIBER.BOTTOM = STACK;
#endif
  CURRENT = &MAIN_FIBER;
  return &MAIN_FIBER;
}

FeporFiber *fepor_fiber_create(void (*ENTRY)(void *), void *ARG) {
  FeporFiber *FIBER = calloc(1, sizeof(*FIBER));
  if (!FIBER) {
    return NULL;
  }
  FIBER->MAP = mmap(NULL, GUARD_BYTES + STACK_BYTES, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (FIBER->MAP == MAP_FAILED) {
    free(FIBER);
    return NULL;
  }
  mprotect(FIBER->MAP, GUARD_BYTES, PROT_NONE);
  FIBER->ENTRY = ENTRY;
  FIBER->ARG = ARG;
  FIBER->BOTTOM = (char *)FIBER->MAP + GUARD_BYTES;
  FIBER->BYTES = STACK_BYTES;
  getcontext(&FIBER->CONTEXT);
  FIBER->CONTEXT.uc_stack.ss_sp = (char *)FIBER->MAP + GUARD_BYTES;
  FIBER->CONTEXT.uc_stack.ss_size = STACK_BYTES;
  FIBER->CONTEXT.uc_link = NULL;
  makecontext(&FIBER->CONTEXT, run_fiber, 0);
  return FIBER;
}

FeporFiber *fepor_fiber_current(void) {
  return CURRENT;
}

void fepor_fiber_switch(FeporFiber *TO) {
  FeporFiber *FROM = CURRENT;
  void *FAKE_STACK = NULL;
  CURRENT = TO;
  SWITCH_START(&FAKE_STACK, TO);
  swapcontext(&FROM->CONTEXT, &TO->CONTEXT);
  SWITCH_FINISH(FAKE_STACK);
}

void fepor_fiber_delete(FeporFiber *FIBER) {
  munmap(FIBER->MAP, GUARD_BYTES + STACK_BYTES);
  free(FIBER);
}

void fepor_fiber_to_thread(void) {
  CURRENT = NULL;
}

#endif
