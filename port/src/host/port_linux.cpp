// the crash report and the stall dump of the linux build. windows has its own in main.c and port_runtime.cpp
#ifndef _WIN32
#include "game/port_platform.h"

#include <aurora/aurora.h>
#include <dirent.h>
#include <dlfcn.h>
#include <execinfo.h>
#include <signal.h>
#include <sys/syscall.h>
#include <ucontext.h>
#include <unistd.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

namespace {

void print_stack(std::FILE *OUT, const char *PREFIX) {
  void *FRAMES[32];
  const int COUNT = backtrace(FRAMES, 32);
  for (int i = 0; i < COUNT; ++i) {
    char NAME[256];
    unsigned long long OFFSET;
    if (fepor_symbol_lookup(FRAMES[i], NAME, sizeof(NAME), &OFFSET)) {
      std::fprintf(OUT, "%s#%02d %s+0x%llx\n", PREFIX, i, NAME, OFFSET);
    } else {
      // the library, so the address can be looked up in it later
      Dl_info INFO{};
      const bool FOUND = dladdr(FRAMES[i], &INFO) && INFO.dli_fname;
      std::fprintf(OUT, "%s#%02d %p %s+0x%zx %s\n", PREFIX, i, FRAMES[i], FOUND ? INFO.dli_fname : "?",
                   FOUND ? static_cast<size_t>(static_cast<char *>(FRAMES[i]) - static_cast<char *>(INFO.dli_fbase)) : size_t(0),
                   FOUND && INFO.dli_sname ? INFO.dli_sname : "");
    }
  }
}

// not async signal safe, but the process is lost anyway and the alarm ends a handler that hangs
void report_crash(int SIGNAL, siginfo_t *INFO, void *CONTEXT) {
  static std::atomic<bool> REPORTING{false};
  if (REPORTING.exchange(true)) {
    pause();
  }
  alarm(20);
  const auto *UC = static_cast<const ucontext_t *>(CONTEXT);
  std::fprintf(stderr, "fepor: exception signal %d at %p, address %p\n", SIGNAL,
               reinterpret_cast<void *>(UC->uc_mcontext.gregs[REG_RIP]), INFO->si_addr);
  print_stack(stderr, "  ");
  std::fflush(stderr);
  _exit(3);
}

void report_stall(int) {
  std::printf("fepor: stall thread %ld\n", static_cast<long>(syscall(SYS_gettid)));
  print_stack(stdout, "fepor: stall   ");
  std::fflush(stdout);
}

}

// aurora takes the game's main memory from calloc, which glibc starts 16 bytes into a page. the console's is page
// aligned, as windows' is, and the game's heaps and their 32 byte blocks count from it. the link wraps calloc for this
extern "C" void *__real_calloc(size_t COUNT, size_t SIZE);
extern "C" void *__wrap_calloc(size_t COUNT, size_t SIZE) {
  if (COUNT == 1 && SIZE == MEM1_DEFAULT_SIZE) {
    void *MEMORY = nullptr;
    if (posix_memalign(&MEMORY, 64 * 1024, SIZE) != 0) return nullptr;
    std::memset(MEMORY, 0, SIZE);
    return MEMORY;
  }
  return __real_calloc(COUNT, SIZE);
}

void fepor_install_crash_handler(void) {
  // the handler needs a stack of its own for a stack overflow, this covers the calling thread
  static char STACK[256 * 1024];
  stack_t ALTERNATE{};
  ALTERNATE.ss_sp = STACK;
  ALTERNATE.ss_size = sizeof(STACK);
  sigaltstack(&ALTERNATE, nullptr);
  struct sigaction ACTION{};
  ACTION.sa_sigaction = report_crash;
  ACTION.sa_flags = SA_SIGINFO | SA_ONSTACK;
  for (const int SIGNAL : {SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGTRAP, SIGABRT}) {
    sigaction(SIGNAL, &ACTION, nullptr);
  }
  struct sigaction STALL{};
  STALL.sa_handler = report_stall;
  STALL.sa_flags = SA_RESTART;
  sigaction(SIGUSR2, &STALL, nullptr);
}

void fepor_dump_stacks(void) {
  DIR *TASKS = opendir("/proc/self/task");
  if (!TASKS) return;
  const long SELF = syscall(SYS_gettid);
  while (const dirent *ENTRY = readdir(TASKS)) {
    const long TID = std::atol(ENTRY->d_name);
    if (TID <= 0 || TID == SELF) continue;
    syscall(SYS_tgkill, getpid(), TID, SIGUSR2);
    // one thread at a time, so their lines don't mix
    usleep(50 * 1000);
  }
  closedir(TASKS);
}
#endif
