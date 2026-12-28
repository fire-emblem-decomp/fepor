#include <aurora/aurora.h>
#include <aurora/dvd.h>
#include <aurora/event.h>
#include <aurora/main.h>
#include <dolphin/dvd.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>

#include "game/port_battle_trace.h"
#include "game/port_audio.h"
#include "game/port_boot.h"
#include "game/port_text_log.h"
#include "game/port_clock.h"
#include "game/port_button_icons.h"
#include "game/port_controls.h"
#include "game/port_disc_direct.h"
#include "game/port_disc_select.h"
#include "game/port_dol_data.h"
#include "game/port_interp.h"
#include "game/port_map_pace.h"
#include "game/port_mem.h"
#include "game/port_options.h"
#include "game/port_pad.h"
#include "game/port_page.h"
#include "game/port_perf.h"
#include "game/port_platform.h"
#include "game/port_rumble.h"
#include "game/port_runtime.h"
#include "game/port_shader_list.h"
#include "game/port_texobj.h"
#include "game/port_textures.h"
#include "game/port_video_mode.h"
#include "game/port_wide.h"
#include "game/port_window.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <timeapi.h>
#pragma comment(lib, "winmm.lib")
#endif

u8 *port_mem1;

static SDL_ThreadID WINDOW_THREAD;
static Uint64 START;
static Uint64 LAST_RETRACE;
static int HAVE_RETRACE;
static SDL_AtomicInt TV_FORMAT = {VI_PAL};
static SDL_AtomicInt REQUESTED_FORMAT = {VI_PAL};
static SDL_AtomicInt FORMAT_FLUSHED;
static double SECONDS;
// the real time limit, which a machine that draws on its cpu sets longer (FEPOR_WALL_SECONDS). the game time limit
// stays SECONDS, some test routes end there
static double WALL_SECONDS;
static unsigned int FRAMES;
static bool FRAME_OPEN;
static bool COPIED_DISPLAY;
static bool EXITING;
// where a ticked run spends its real time, in nanoseconds, for the speed report
static Uint64 NS_BEGIN;
static Uint64 NS_PRESENT;
static Uint64 NS_IDLE;

typedef struct {
  FeporFiber *FIBER;
  const char *NAME;
  void (*ENTRY)(void);
} RetraceThread;

static FeporFiber *MAIN_FIBER;
static RetraceThread RETRACE_THREADS[2];

static void run_retrace_thread(void *ARG) {
  RetraceThread *THREAD = ARG;
  printf("fepor: game thread %s started\n", THREAD->NAME);
  THREAD->ENTRY();
}

void fepor_start_retrace_thread(const char *NAME, void (*ENTRY)(void)) {
  for (int i = 0; i < SDL_arraysize(RETRACE_THREADS); i++) {
    RetraceThread *THREAD = &RETRACE_THREADS[i];
    if (!THREAD->FIBER) {
      THREAD->NAME = NAME;
      THREAD->ENTRY = ENTRY;
      THREAD->FIBER = fepor_fiber_create(run_retrace_thread, THREAD);
      if (THREAD->FIBER) {
        fepor_fiber_switch(THREAD->FIBER);
        return;
      }
      break;
    }
  }
  fprintf(stderr, "fepor: cannot start game thread %s\n", NAME);
  abort();
}

#ifdef _WIN32
static LONG WINAPI report_exception(EXCEPTION_POINTERS *EXCEPTION) {
  static LONG REPORTING;
  if (InterlockedExchange(&REPORTING, 1)) {
    return EXCEPTION_EXECUTE_HANDLER;
  }

  EXCEPTION_RECORD *RECORD = EXCEPTION->ExceptionRecord;
  MEMORY_BASIC_INFORMATION REGION;
  DWORD64 ADDRESS = (DWORD64)(uintptr_t)RECORD->ExceptionAddress;
  HMODULE MODULE = NULL;
  char NAME[MAX_PATH] = "<unknown>";
  if (VirtualQuery(RECORD->ExceptionAddress, &REGION, sizeof(REGION))) {
    MODULE = REGION.AllocationBase;
    GetModuleFileNameA(MODULE, NAME, sizeof(NAME));
  }
  fprintf(stderr, "fepor: exception 0x%08lX at 0x%llX (%s+0x%llX)\n",
          RECORD->ExceptionCode, ADDRESS, NAME, ADDRESS - (DWORD64)(uintptr_t)MODULE);
  if (RECORD->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && RECORD->NumberParameters >= 2) {
    fprintf(stderr, "fepor: access operation %llu at 0x%llX\n",
            (DWORD64)RECORD->ExceptionInformation[0], (DWORD64)RECORD->ExceptionInformation[1]);
  }

  HANDLE PROCESS = GetCurrentProcess();
  SymSetOptions(SYMOPT_DEFERRED_LOADS | SYMOPT_UNDNAME | SYMOPT_LOAD_LINES);
  if (SymInitialize(PROCESS, NULL, TRUE)) {
    CONTEXT CONTEXT_COPY = *EXCEPTION->ContextRecord;
    STACKFRAME64 FRAME = {0};
#if defined(_M_X64)
    const DWORD MACHINE = IMAGE_FILE_MACHINE_AMD64;

    if (CONTEXT_COPY.Rip == 0 &&
        RECORD->ExceptionCode == EXCEPTION_ACCESS_VIOLATION &&
        RECORD->NumberParameters >= 2 && RECORD->ExceptionInformation[0] == 8) {
      DWORD64 RETURN_ADDRESS;
      if (ReadProcessMemory(PROCESS, (const void *)(uintptr_t)CONTEXT_COPY.Rsp,
                            &RETURN_ADDRESS, sizeof(RETURN_ADDRESS), NULL)) {
        CONTEXT_COPY.Rip = RETURN_ADDRESS;
        CONTEXT_COPY.Rsp += sizeof(RETURN_ADDRESS);
      }
    }
    FRAME.AddrPC.Offset = CONTEXT_COPY.Rip;
    FRAME.AddrFrame.Offset = CONTEXT_COPY.Rbp;
    FRAME.AddrStack.Offset = CONTEXT_COPY.Rsp;
#elif defined(_M_IX86)
    const DWORD MACHINE = IMAGE_FILE_MACHINE_I386;

    if (CONTEXT_COPY.Eip == 0 &&
        RECORD->ExceptionCode == EXCEPTION_ACCESS_VIOLATION &&
        RECORD->NumberParameters >= 2 && RECORD->ExceptionInformation[0] == 8) {
      DWORD RETURN_ADDRESS;
      if (ReadProcessMemory(PROCESS, (const void *)(uintptr_t)CONTEXT_COPY.Esp,
                            &RETURN_ADDRESS, sizeof(RETURN_ADDRESS), NULL)) {
        CONTEXT_COPY.Eip = RETURN_ADDRESS;
        CONTEXT_COPY.Esp += sizeof(RETURN_ADDRESS);
      }
    }
    FRAME.AddrPC.Offset = CONTEXT_COPY.Eip;
    FRAME.AddrFrame.Offset = CONTEXT_COPY.Ebp;
    FRAME.AddrStack.Offset = CONTEXT_COPY.Esp;
#endif
    FRAME.AddrPC.Mode = AddrModeFlat;
    FRAME.AddrFrame.Mode = AddrModeFlat;
    FRAME.AddrStack.Mode = AddrModeFlat;
    for (int i = 0; i < 32 && FRAME.AddrPC.Offset; i++) {
      union {
        SYMBOL_INFO SYMBOL;
        char STORAGE[sizeof(SYMBOL_INFO) + MAX_SYM_NAME];
      } BUFFER = {0};
      SYMBOL_INFO *SYMBOL = &BUFFER.SYMBOL;
      DWORD64 DISPLACEMENT;
      DWORD LINE_OFFSET;
      IMAGEHLP_LINE64 LINE = {0};
      SYMBOL->SizeOfStruct = sizeof(*SYMBOL);
      SYMBOL->MaxNameLen = MAX_SYM_NAME;
      LINE.SizeOfStruct = sizeof(LINE);
      fprintf(stderr, "  #%02d 0x%llX", i, FRAME.AddrPC.Offset);
      if (SymFromAddr(PROCESS, FRAME.AddrPC.Offset, &DISPLACEMENT, SYMBOL)) {
        fprintf(stderr, " %s+0x%llX", SYMBOL->Name, DISPLACEMENT);
        if (SymGetLineFromAddr64(PROCESS, FRAME.AddrPC.Offset, &LINE_OFFSET, &LINE)) {
          fprintf(stderr, " (%s:%lu)", LINE.FileName, LINE.LineNumber);
        }
      }
      fputc('\n', stderr);
      if (!StackWalk64(MACHINE, PROCESS, GetCurrentThread(), &FRAME, &CONTEXT_COPY, NULL,
                       SymFunctionTableAccess64, SymGetModuleBase64, NULL)) {
        break;
      }
    }
    SymCleanup(PROCESS);
  }
  fflush(stderr);
  return EXCEPTION_EXECUTE_HANDLER;
}
#endif

void fepor_init_cpp_exceptions(void) {
#ifdef _WIN32
  SetUnhandledExceptionFilter(report_exception);
#else
  fepor_install_crash_handler();
#endif
}

static void log_callback(AuroraLogLevel LEVEL, const char *MODULE, const char *MESSAGE, unsigned int LEN) {
  static const char *NAMES[] = {"DEBUG", "INFO", "WARNING", "ERROR", "FATAL"};
  FILE *LOG_STREAM = LEVEL >= LOG_ERROR ? stderr : stdout;
  fprintf(LOG_STREAM, "[%s: %s] %.*s\n", NAMES[LEVEL], MODULE, (int)LEN, MESSAGE);
  if (LEVEL == LOG_FATAL) {
#ifdef _WIN32
    RaiseException(0xE000FE09, EXCEPTION_NONCONTINUABLE, 0, NULL);
#endif
    abort();
  }
}

static bool PAUSED;
static FeporPauseStats PAUSE_STATS;
// FEPOR_TEST_FOCUS_LOSS=<frame>:<ms> makes the first pump at or after that game frame take the same path as aurora's
// pause event and hold for <ms> of real time. it needs window.pause_on_focus_lost, and aurora itself pauses only after
// the window has had focus once, which a background test window never has
static unsigned int TEST_PAUSE_FRAME;
static unsigned int TEST_PAUSE_MS;
static bool TEST_PAUSE_PENDING;
static bool TEST_PAUSE_ACTIVE;

static void read_test_pause(void) {
  const char *VALUE = getenv("FEPOR_TEST_FOCUS_LOSS");
  unsigned int FRAME;
  unsigned int MS;
  if (VALUE && sscanf(VALUE, "%u:%u", &FRAME, &MS) == 2) {
    TEST_PAUSE_FRAME = FRAME;
    TEST_PAUSE_MS = MS;
    TEST_PAUSE_PENDING = true;
  }
}

// the same from a step of FEPOR_TEST_PAGE, at once
void fepor_test_pause(unsigned int MS) {
  TEST_PAUSE_FRAME = 0;
  TEST_PAUSE_MS = MS;
  TEST_PAUSE_PENDING = true;
}

static void handle_events(const AuroraEvent *EVENT) {
  while (EVENT && EVENT->type != AURORA_NONE) {
    if (EVENT->type == AURORA_EXIT) {
      EXITING = true;
    } else if (EVENT->type == AURORA_PAUSED) {
      // aurora also reports a pause for a hidden window with the option off, which keeps its old behaviour
      PAUSED = fepor_option_int(FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST) != 0;
    } else if (EVENT->type == AURORA_UNPAUSED) {
      PAUSED = false;
    } else if (EVENT->type == AURORA_SDL_EVENT) {
      fepor_window_event(&EVENT->sdl);
    }
    ++EVENT;
  }
}

// the window is not focused and aurora's window.pause_on_focus_lost is on. aurora's update call blocks in its event
// wait while paused, so the window thread makes no tick and no frame, and every thread that waits for one waits on.
// the held clock also keeps the host's real time bookkeeping from counting the pause
static void hold_while_paused(void) {
  const Uint64 T0 = SDL_GetTicksNS();
  const unsigned long long TICK0 = fepor_tick_count();
  const unsigned long long RETRACE0 = VIGetRetraceCount();
  const unsigned int FRAME0 = FRAMES;
  fepor_clock_hold(TRUE);
  fepor_audio_hold(TRUE);
  fepor_rumble_stop();
  printf("fepor: paused at tick %llu frame %u\n", TICK0, FRAME0);
  while (PAUSED && !EXITING) {
    if (TEST_PAUSE_ACTIVE) {
      SDL_Delay(10);
      if ((SDL_GetTicksNS() - T0) / 1000000 >= TEST_PAUSE_MS) {
        PAUSED = false;
      }
      handle_events(aurora_update());
    } else {
      handle_events(aurora_update());
    }
  }
  fepor_clock_hold(FALSE);
  const Uint64 HELD = SDL_GetTicksNS() - T0;
  START += HELD;
  LAST_RETRACE += HELD;
  PAUSE_STATS.COUNT++;
  if (TEST_PAUSE_ACTIVE) {
    PAUSE_STATS.FORCED++;
  }
  PAUSE_STATS.TICK_DELTA += fepor_tick_count() - TICK0;
  PAUSE_STATS.RETRACE_DELTA += VIGetRetraceCount() - RETRACE0;
  PAUSE_STATS.FRAME_DELTA += FRAMES - FRAME0;
  PAUSE_STATS.HELD_MS += (unsigned int)(HELD / 1000000);
  TEST_PAUSE_ACTIVE = false;
  printf("fepor: resumed at tick %llu frame %u after %u ms\n", fepor_tick_count(), FRAMES, (unsigned int)(HELD / 1000000));
}

void fepor_pause_stats(FeporPauseStats *STATS) {
  *STATS = PAUSE_STATS;
}

// the port's own page is open. the game's ticks, retraces, clock and sound stand still where a frame of the game would begin, and
// the page is drawn over the last picture until it closes. the other game threads get no turn meanwhile
static void hold_for_page(void) {
  if (EXITING || !fepor_page_holds()) {
    return;
  }
  const Uint64 T0 = SDL_GetTicksNS();
  const unsigned long long TICK0 = fepor_tick_count();
  const unsigned long long RETRACE0 = VIGetRetraceCount();
  const OSTime TIME0 = OSGetTime();
  const unsigned long long GAME0 = fepor_game_ns();
  FeporPageStats HOLD = {0};
  fepor_clock_hold(TRUE);
  fepor_clock_freeze(TRUE);
  fepor_audio_hold(TRUE);
  fepor_rumble_stop();
  printf("fepor: held for the page at tick %llu frame %u\n", TICK0, FRAMES);
  while (fepor_page_holds() && !EXITING) {
    const Uint64 FRAME_START = SDL_GetTicksNS();
    if (aurora_begin_frame()) {
      fepor_options_ui_frame();
      fepor_options_commit();
      fepor_textures_frame();
      aurora_end_frame();
      fepor_page_presented();
      HOLD.HOLD_FRAMES++;
    }
    // the icons follow the device on the page too
    fepor_icons_tick();
    if (!fepor_speed_is_max()) {
      const Uint64 PASSED = SDL_GetTicksNS() - FRAME_START;
      if (PASSED < SDL_NS_PER_SECOND / 60) {
        fepor_delay(SDL_NS_PER_SECOND / 60 - PASSED);
      }
    }
    handle_events(aurora_update());
    if (WALL_SECONDS > 0 && (SDL_GetTicksNS() - START) / 1.0e9 >= WALL_SECONDS) {
      EXITING = true;
    }
  }
  fepor_audio_hold(FALSE);
  fepor_clock_freeze(FALSE);
  fepor_clock_hold(FALSE);
  const Uint64 HELD = SDL_GetTicksNS() - T0;
  START += HELD;
  LAST_RETRACE += HELD;
  HOLD.TICK_DELTA = fepor_tick_count() - TICK0;
  HOLD.RETRACE_DELTA = VIGetRetraceCount() - RETRACE0;
  HOLD.GAME_US = (long long)(fepor_game_ns() - GAME0) / 1000;
  HOLD.OS_US = (long long)OSTicksToMicroseconds(OSGetTime() - TIME0);
  fepor_page_hold_done(&HOLD);
  printf("fepor: the game goes on at tick %llu frame %u after %u ms\n", fepor_tick_count(), FRAMES, (unsigned int)(HELD / 1000000));
}

static void pump_events(void) {
  FEPOR_PERF_PHASE(FEPOR_PERF_PUMP);
  handle_events(aurora_update());
  if (TEST_PAUSE_PENDING && FRAMES >= TEST_PAUSE_FRAME && fepor_option_int(FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST)) {
    TEST_PAUSE_PENDING = false;
    TEST_PAUSE_ACTIVE = true;
    PAUSED = true;
  }
  if (PAUSED) {
    hold_while_paused();
  }
  if (WALL_SECONDS > 0 && (SDL_GetTicksNS() - START) / 1.0e9 >= WALL_SECONDS) {
    EXITING = true;
  }
  // a ticked run also ends after SECONDS of game time, which a fast run reaches long before the real limit
  if (SECONDS > 0 && fepor_speed_enabled() && fepor_tick_ns() / 1.0e9 >= SECONDS) {
    EXITING = true;
  }
  FEPOR_PERF_PHASE(FEPOR_PERF_GAME);
}

void fepor_request_exit(void) {
  EXITING = true;
}

void fepor_state_init(void);

void fepor_boot_phase(const char *PHASE) {
  if (strcmp(PHASE, "process scheduler initialized") == 0) {
    fepor_state_init();
  }
  if (FRAMES == 0) {
    printf("fepor: %s\n", PHASE);
    FEPOR_MEM_STEP(PHASE);
  }
}

// FEPOR_TEST_STALL=<tick>:<ms>[,...] holds the window thread for that long in the game's part of a frame, as a slow load or a
// shader compile does, at the first frame of that tick or later
static void test_stall(void) {
  static const char *NEXT;
  static unsigned int TICK;
  static unsigned int MS;
  static bool STARTED;
  if (!STARTED) {
    STARTED = true;
    const char *VALUE = getenv("FEPOR_TEST_STALL");
    NEXT = VALUE && sscanf(VALUE, "%u:%u", &TICK, &MS) == 2 ? VALUE : NULL;
  }
  if (!NEXT || fepor_tick_count() < TICK) {
    return;
  }
  SDL_DelayNS((Uint64)MS * SDL_NS_PER_MS);
  printf("fepor: test stall of %u ms at tick %llu\n", MS, fepor_tick_count());
  NEXT = strchr(NEXT, ',');
  if (NEXT && sscanf(++NEXT, "%u:%u", &TICK, &MS) != 2) {
    NEXT = NULL;
  }
}

int fepor_begin_game_frame(void) {
  while (!EXITING && !FRAME_OPEN) {
    pump_events();
    hold_for_page();
    if (!EXITING) {
      const Uint64 T0 = SDL_GetTicksNS();
      fepor_blocking_begin();
      FEPOR_PERF_PHASE(FEPOR_PERF_BEGIN);
      FRAME_OPEN = aurora_begin_frame();
      FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
      fepor_blocking_end();
      FEPOR_PERF_PHASE(FEPOR_PERF_GAME);
      NS_BEGIN += SDL_GetTicksNS() - T0;
    }
    if (!FRAME_OPEN) {
      fepor_blocking_begin();
      SDL_Delay(1);
      fepor_blocking_end();
    }
  }
  if (!EXITING) {
    // aurora compiles a new pipeline in the background and leaves its draws out until it is ready, so a first run showed a black map
    // with single models in it. the draws wait for it instead. aurora keeps the switch until it is changed
    static bool WAIT_SET = false;
    if (!WAIT_SET) {
      const char *SKIP = getenv("FEPOR_TEST_SKIP_DRAWS");
      AuroraSetDrawsBlocking(!(SKIP && SKIP[0] == '1'));
      WAIT_SET = true;
    }
    fepor_wide_screen_camera_refresh();
    fepor_interp_frame_open();
    test_stall();
  }
  return !EXITING;
}

// the next aurora frame of a tick that presents extra frames, 0 when the run is ending
int fepor_interp_open_frame(void) {
  bool OPEN = false;
  while (!EXITING && !OPEN) {
    pump_events();
    if (!EXITING) {
      const Uint64 T0 = SDL_GetTicksNS();
      fepor_blocking_begin();
      FEPOR_PERF_PHASE(FEPOR_PERF_BEGIN);
      OPEN = aurora_begin_frame();
      FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
      fepor_blocking_end();
      FEPOR_PERF_PHASE(FEPOR_PERF_GAME);
      NS_BEGIN += SDL_GetTicksNS() - T0;
    }
    if (!OPEN && !EXITING) {
      fepor_blocking_begin();
      SDL_Delay(1);
      fepor_blocking_end();
    }
  }
  return OPEN;
}

void fepor_copy_display(void *DEST, unsigned char CLEAR) {
  // a skipped frame shows the last picture again. what its fades drew is cleared, as the copy does
  if (fepor_pace_hidden_copy()) {
    return;
  }
  // FEPOR_TEST_CLEAR_WHITE=1 clears every frame with white, the colour some scenes leave the clear at, so a bar beside a
  // picture that is not drawn over shows it
  static int CLEAR_WHITE = -1;
  if (CLEAR_WHITE < 0) {
    const char *VALUE = getenv("FEPOR_TEST_CLEAR_WHITE");
    CLEAR_WHITE = VALUE != NULL && VALUE[0] == '1';
  }
  if (CLEAR_WHITE && CLEAR) {
    const GXColor WHITE = {255, 255, 255, 255};
    GXSetCopyClear(WHITE, 0xFFFFFF);
  }
  fepor_wide_disp_copy_src();
  GXCopyDisp(DEST, CLEAR);
  if (!COPIED_DISPLAY) {
    COPIED_DISPLAY = true;
    puts("fepor: first GXCopyDisp");
  }
}

// port_fast_waits.cpp
void fepor_event_trace_frame(void);
// port_late_free.cpp
void fepor_late_free_presented(void);

void fepor_present_frame(void) {
  fepor_boot_phase("presenting the first game frame");
  if (!fepor_interp_before_present()) {
    // the run ended while an extra frame waited, so no frame is open
    FRAME_OPEN = false;
    return;
  }
  // here and not earlier, so a frame that interpolation plays several times keeps its textures until the last time
  fepor_texobj_frame();
  FEPOR_PERF_PHASE(FEPOR_PERF_UI);
  fepor_options_ui_frame();
  fepor_options_commit();
  fepor_options_test_switch_tick(fepor_tick_count());
  fepor_textures_frame();
  const Uint64 T0 = SDL_GetTicksNS();
  fepor_blocking_begin();
  FEPOR_PERF_PHASE(FEPOR_PERF_END);
  fepor_mem_frame_end();
  aurora_end_frame();
  FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
  fepor_blocking_end();
  FEPOR_PERF_PHASE(FEPOR_PERF_HOST);
  fepor_wide_frame();
  fepor_interp_after_present();
  // nothing draws from the memory of this frame any more
  fepor_late_free_presented();
  fepor_page_presented();
  NS_PRESENT += SDL_GetTicksNS() - T0;
  fepor_boot_phase("first game frame finished");
  FRAME_OPEN = false;
  FRAMES++;
  fepor_runtime_frame(FRAMES);
  fepor_event_trace_frame();
  fepor_battle_trace_frame(FRAMES);
  fepor_perf_frame_end(FRAMES);
  fepor_mem_frame_done(FRAMES);
  port_text_frame();
  FEPOR_PERF_PHASE(FEPOR_PERF_GAME);
  if (FRAMES % 60 == 0) {
    printf("fepor: completed %u game frames\n", FRAMES);
  }
}

u32 fepor_tv_format(void) {
  u32 FORMAT = (u32)SDL_GetAtomicInt(&TV_FORMAT);
  switch (FORMAT) {
  case VI_DEBUG:
  case 6:
  case 7:
    return VI_NTSC;
  case VI_DEBUG_PAL:
    return VI_PAL;
  default:
    return FORMAT;
  }
}

void fepor_configure_video(const GXRenderModeObj *MODE) {
  fepor_wide_configure(MODE);
  SDL_SetAtomicInt(&REQUESTED_FORMAT, MODE ? (int)(MODE->viTVmode >> 2) : VI_PAL);
}

void fepor_flush_video(void) {
  VIFlush();
  SDL_SetAtomicInt(&FORMAT_FLUSHED, 1);
}

void fepor_latch_video_format(void) {
  if (SDL_SetAtomicInt(&FORMAT_FLUSHED, 0)) {
    SDL_SetAtomicInt(&TV_FORMAT, SDL_GetAtomicInt(&REQUESTED_FORMAT));
  }
}

// SDL_DelayPrecise sleeps in 1 ms steps, which woke the window thread some 18 times in a retrace wait. one long sleep
// does the bulk and the precise delay only the last part. FEPOR_TEST_DELAY_STEPS=1 gives the old wait
void fepor_delay(unsigned long long NS) {
  static int STEPS = -1;
  if (STEPS < 0) {
    const char *VALUE = getenv("FEPOR_TEST_DELAY_STEPS");
    STEPS = VALUE != NULL && VALUE[0] == '1';
  }
  const Uint64 TARGET = SDL_GetTicksNS() + NS;
  if (!STEPS && NS > 2 * SDL_NS_PER_MS) {
    SDL_DelayNS(NS - 2 * SDL_NS_PER_MS);
  }
  const Uint64 NOW = SDL_GetTicksNS();
  if (NOW < TARGET) {
    SDL_DelayPrecise(TARGET - NOW);
  }
}

// rounds the window thread's idle time may spend delivering disc reads, so one tick holds a whole chain of loads
#define DISC_ROUNDS 1000
// turns every tick gives the other game threads at least. a thread that polls with OSYieldThread does one step per
// turn, where the retrace wait of a real run leaves it the whole idle time (a fraction of the retrace period)
#define IDLE_TURNS 32

static int idle_turns(void) {
  static int TURNS;
  if (!TURNS) {
    const char *VALUE = getenv("FEPOR_SPEED_TURNS");
    TURNS = VALUE && atoi(VALUE) > 0 ? atoi(VALUE) : IDLE_TURNS;
  }
  return TURNS;
}

// the wait for the next retrace of a run that counts ticks. every tick gives the other game threads a turn and then
// delivers the reads they asked for, until a turn asks for no more, so nothing depends on how fast the host's disc
// thread is. FEPOR_SPEED=N spends the rest of 1/N of the retrace period asleep, max does not sleep
static void wait_retrace_ticked(Uint64 PERIOD) {
  const Uint64 NOW = SDL_GetTicksNS();
  const Uint64 IDLE_START = NOW;
  Uint64 SLEEP = 0;
  if (!fepor_speed_is_max()) {
    const Uint64 NEXT_RETRACE = HAVE_RETRACE ? LAST_RETRACE + (Uint64)((double)PERIOD / fepor_speed_factor()) : NOW;
    if (NOW < NEXT_RETRACE) {
      SLEEP = NEXT_RETRACE - NOW;
    }
    LAST_RETRACE = NEXT_RETRACE > NOW ? NEXT_RETRACE : NOW;
    HAVE_RETRACE = 1;
  }
  for (int ROUND = 0; ROUND < DISC_ROUNDS; ROUND++) {
    if (SLEEP) {
      fepor_window_sleep(TRUE);
    }
    fepor_blocking_begin();
    if (SLEEP) {
      FEPOR_PERF_PHASE(FEPOR_PERF_SLEEP);
      fepor_delay(SLEEP);
    }
    FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
    fepor_blocking_end();
    if (SLEEP) {
      fepor_window_sleep(FALSE);
      SLEEP = 0;
    }
    FEPOR_PERF_PHASE(FEPOR_PERF_DISC);
    if (!fepor_disc_settle() && ROUND + 1 >= idle_turns()) {
      break;
    }
  }
  fepor_clock_tick(PERIOD);
  pump_events();
  fepor_controls_tick();
  fepor_icons_tick();
  NS_IDLE += SDL_GetTicksNS() - IDLE_START;
}

int fepor_wait_retrace(void) {
  const Uint64 PERIOD = SDL_NS_PER_SECOND / (fepor_tv_format() == VI_PAL ? 50 : 60);
  if (SDL_GetCurrentThreadID() != WINDOW_THREAD) {
    if (fepor_speed_enabled()) {
      fepor_clock_wait_tick();
      return 0;
    }
    fepor_blocking_begin();
    SDL_DelayPrecise(PERIOD);
    fepor_blocking_end();
    return 0;
  }
  if (MAIN_FIBER && fepor_fiber_current() != MAIN_FIBER) {
    fepor_fiber_switch(MAIN_FIBER);
    return 0;
  }
  if (fepor_speed_enabled()) {
    wait_retrace_ticked(PERIOD);
    return 1;
  }
  const Uint64 NOW = SDL_GetTicksNS();
  const Uint64 NEXT_RETRACE = HAVE_RETRACE ? LAST_RETRACE + PERIOD : NOW;
  if (NOW < NEXT_RETRACE) {
    fepor_window_sleep(TRUE);
    fepor_blocking_begin();
    FEPOR_PERF_PHASE(FEPOR_PERF_SLEEP);
    fepor_delay(NEXT_RETRACE - NOW);
    FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
    fepor_blocking_end();
    fepor_window_sleep(FALSE);
  }
  LAST_RETRACE = NEXT_RETRACE > NOW ? NEXT_RETRACE : NOW;
  HAVE_RETRACE = 1;
  // the real clock counts ticks too, for the logs and the tests. the game reads none of it
  fepor_clock_tick(PERIOD);
  pump_events();
  fepor_controls_tick();
  fepor_icons_tick();
  return 1;
}

void fepor_run_retrace_threads(void) {
  if (!EXITING) {
    for (int i = 0; i < SDL_arraysize(RETRACE_THREADS); i++) {
      if (RETRACE_THREADS[i].FIBER) {
        fepor_fiber_switch(RETRACE_THREADS[i].FIBER);
      }
    }
  }
}

#ifdef _WIN32
static bool is_double_clicked(void) {
  DWORD PIDS[2];
  if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) != FILE_TYPE_CHAR) {
    return false;
  }
  return GetConsoleProcessList(PIDS, 2) == 1;
}
#endif

static void print_usage(FILE *STREAM) {
  fputs("usage: fepor [--iso <path>] [--dol <path>] [--seconds N] [--capture-dir <dir> [--capture-every N]]"
        " [--input-script <file>] [--audio-dump <wav>] [--set <option>=<value> ...]\n"
        "       fepor --list-options\n       fepor --check-shaders <pipeline_cache.db>\n", STREAM);
}

int main(int ARGC, char *ARGV[]) {
  static char USER_DIR[1024];
  static char CACHE_DIR[1024];
  static char RESOLVED_ISO[4096];
  char ERR_MSG[512] = "";
  const char *ISO = NULL;
  const char *DOL = NULL;
  const char *CAPTURE_DIR = NULL;
  const char *INPUT_SCRIPT = NULL;
  const char *AUDIO_DUMP = NULL;
  const char *SETS[64];
  int SET_COUNT = 0;
  const char *USER_OVERRIDE = getenv("FEPOR_USER_DIR");
  unsigned int CAPTURE_EVERY = 0;
  bool EXPLICIT_ISO = false;
  bool DRAGGED_ISO = false;
  bool BAD_ARGS = false;
  // started without a console, so only a message box can say why nothing happens
  bool OWN_CONSOLE = false;
  FeporDiscSource DISC_SOURCE = FEPOR_DISC_NONE;

  setvbuf(stdout, NULL, _IONBF, 0);
#ifdef _WIN32
  SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
  OWN_CONSOLE = is_double_clicked();
#endif
  for (int i = 1; i < ARGC; i++) {
    if (strcmp(ARGV[i], "--help") == 0 || strcmp(ARGV[i], "-h") == 0) {
      print_usage(stdout);
      return 0;
    }
    if (strcmp(ARGV[i], "--list-options") == 0) {
      fepor_options_print();
      return 0;
    }
    if (strcmp(ARGV[i], "--check-shaders") == 0 && i + 1 < ARGC) {
      return fepor_shader_list_print(ARGV[i + 1]);
    }
  }
  if (ARGC == 2 && ARGV[1][0] && ARGV[1][0] != '-') {
    ISO = ARGV[1];
    DRAGGED_ISO = true;
  } else {
    if (ARGC % 2 == 0) {
      BAD_ARGS = true;
    }
    for (int i = 1; !BAD_ARGS && i + 1 < ARGC; i += 2) {
      if (strcmp(ARGV[i], "--set") == 0 && *ARGV[i + 1] && SET_COUNT < (int)SDL_arraysize(SETS)) {
        SETS[SET_COUNT++] = ARGV[i + 1];
        continue;
      }
      if (strcmp(ARGV[i], "--iso") == 0 && *ARGV[i + 1]) {
        ISO = ARGV[i + 1];
        EXPLICIT_ISO = true;
        continue;
      }
      if (strcmp(ARGV[i], "--dol") == 0 && *ARGV[i + 1]) {
        DOL = ARGV[i + 1];
        continue;
      }
      if (strcmp(ARGV[i], "--capture-dir") == 0 && *ARGV[i + 1]) {
        CAPTURE_DIR = ARGV[i + 1];
        continue;
      }
      if (strcmp(ARGV[i], "--input-script") == 0 && *ARGV[i + 1]) {
        INPUT_SCRIPT = ARGV[i + 1];
        continue;
      }
      if (strcmp(ARGV[i], "--audio-dump") == 0 && *ARGV[i + 1]) {
        AUDIO_DUMP = ARGV[i + 1];
        continue;
      }
      if (strcmp(ARGV[i], "--capture-every") == 0) {
        const char *VALUE = ARGV[i + 1];
        char *END;
        errno = 0;
        unsigned long EVERY = strtoul(VALUE, &END, 10);
        if (*VALUE >= '0' && *VALUE <= '9' && !*END && !errno && EVERY > 0 && EVERY <= UINT_MAX) {
          CAPTURE_EVERY = (unsigned int)EVERY;
          continue;
        }
      }
      if (strcmp(ARGV[i], "--seconds") == 0) {
        char *END;
        errno = 0;
        SECONDS = strtod(ARGV[i + 1], &END);
        if (!errno && END != ARGV[i + 1] && !*END && isfinite(SECONDS) && SECONDS > 0) {
          continue;
        }
      }
      BAD_ARGS = true;
    }
  }
  if (BAD_ARGS || (CAPTURE_EVERY && !CAPTURE_DIR)) {
    print_usage(stderr);
    if (OWN_CONSOLE) {
      fepor_disc_error_box("These start options can't be used. Drop one disc image on the program, or start it without any.");
    }
    return 2;
  }

  const char *BASE = SDL_GetBasePath();
  if (!BASE || snprintf(USER_DIR, sizeof(USER_DIR), "%suser", BASE) >= sizeof(USER_DIR) ||
      snprintf(CACHE_DIR, sizeof(CACHE_DIR), "%scache", BASE) >= sizeof(CACHE_DIR)) {
    fputs("fepor: cannot resolve executable directory\n", stderr);
    return 1;
  }
  // sdl takes utf-8 on every system. _mkdir reads the path in the pc's code page and made no cache folder below one with an umlaut
  SDL_CreateDirectory(USER_DIR);
  SDL_CreateDirectory(CACHE_DIR);
  const char *ACTIVE_USER_DIR = USER_OVERRIDE && *USER_OVERRIDE ? USER_OVERRIDE : USER_DIR;
  const bool SCRIPTED = SECONDS || INPUT_SCRIPT || CAPTURE_DIR;
  const bool INTERACTIVE = !SCRIPTED && (!EXPLICIT_ISO || OWN_CONSOLE);
#ifdef _WIN32
  // read the desktop in physical pixels before any file dialog or window is created
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  if (OWN_CONSOLE) {
    FreeConsole();
  }
#endif
  if (!ISO) {
    const int PICK = fepor_disc_select(BASE, ACTIVE_USER_DIR, INTERACTIVE, RESOLVED_ISO, sizeof(RESOLVED_ISO), &DISC_SOURCE);
    if (PICK == 0) {
      return 0;
    }
    if (PICK < 0) {
      const char *TEXT = "There is no disc image to play. Drop your GFEP01 image on the program, put it beside the program, or start it with --iso <path>.";
      fprintf(stderr, "fepor: no disc image. %s\n", TEXT);
      if (INTERACTIVE) {
        fepor_disc_error_box(TEXT);
      }
      return 2;
    }
    ISO = RESOLVED_ISO;
  }

  const char *WALL = getenv("FEPOR_WALL_SECONDS");
  WALL_SECONDS = SECONDS > 0 && WALL && atof(WALL) > SECONDS ? atof(WALL) : SECONDS;
  if (!fepor_clock_init() || !fepor_runtime_init(CAPTURE_DIR, CAPTURE_EVERY, INPUT_SCRIPT)) {
    return 2;
  }
#ifdef _WIN32
  if (fepor_speed_fast()) {
    // aurora waits for the gpu in sleeps of 100 microseconds, which last a whole timer period at the default 15.6 ms
    timeBeginPeriod(1);
  }
#endif

  if (!fepor_options_init(ACTIVE_USER_DIR, SETS, SET_COUNT)) {
    return 2;
  }
  read_test_pause();
  fepor_perf_init();
  fepor_mem_init();
  if (AUDIO_DUMP && !fepor_audio_open_dump(AUDIO_DUMP)) {
    fprintf(stderr, "fepor: cannot open audio dump %s\n", AUDIO_DUMP);
    fepor_audio_shutdown();
    return 1;
  }

  AuroraConfig CONFIG = {0};
  CONFIG.appName = "fepor";
  CONFIG.userPath = ACTIVE_USER_DIR;
  CONFIG.cachePath = CACHE_DIR;
  CONFIG.resourcesPath = fepor_shader_lists_check(CACHE_DIR, BASE);
  CONFIG.logCallback = &log_callback;
  CONFIG.mem1Size = MEM1_DEFAULT_SIZE;
  CONFIG.mem2Size = ARAM_DEFAULT_SIZE;
  CONFIG.emulateXfb = true;
  CONFIG.vsync = fepor_option_int(FEPOR_OPT_WINDOW_VSYNC) != 0;
  CONFIG.startFullscreen = fepor_option_int(FEPOR_OPT_WINDOW_FULLSCREEN) != 0;
  CONFIG.pauseOnFocusLost = fepor_option_int(FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST) != 0;
  CONFIG.msaa = fepor_option_msaa_samples();
  CONFIG.allowTextureDumps = fepor_option_int(FEPOR_OPT_GRAPHICS_TEXTURE_DUMP) != 0;
  fepor_option_window_size(&CONFIG.windowWidth, &CONFIG.windowHeight);
  fepor_platform_config(&CONFIG);
  // FEPOR_TEST_WINDOW_SIZE=<width>x<height> gives a test run a window shape the size option does not list
  {
    const char *TEST_SIZE = getenv("FEPOR_TEST_WINDOW_SIZE");
    unsigned int TEST_WIDTH = 0;
    unsigned int TEST_HEIGHT = 0;
    if (TEST_SIZE != NULL && sscanf(TEST_SIZE, "%ux%u", &TEST_WIDTH, &TEST_HEIGHT) == 2 && TEST_WIDTH && TEST_HEIGHT) {
      CONFIG.windowWidth = TEST_WIDTH;
      CONFIG.windowHeight = TEST_HEIGHT;
    }
  }
#ifdef _WIN32
  const char *WINDOW_MODE = getenv("FEPOR_WINDOW");
  const bool BACKGROUND = WINDOW_MODE != NULL && strcmp(WINDOW_MODE, "background") == 0;
  if (BACKGROUND) {
    // test runs must not slow the user's desktop
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
  }
  const int DESKTOP_RIGHT = GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN);
  if (BACKGROUND) {
    SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, "0");
    CONFIG.windowPosX = DESKTOP_RIGHT + 64;
    CONFIG.windowPosY = 64;
  }
#endif
  fepor_window_plan(&CONFIG);
  FEPOR_MEM_STEP("options and window plan");
  AuroraInfo INFO = aurora_initialize(ARGC, ARGV, &CONFIG);
  FEPOR_MEM_STEP("aurora_initialize");
  fepor_controls_init();
  fepor_pad_init();
  FEPOR_MEM_STEP("controls");
  fepor_icons_init();
  fepor_page_init();
  FEPOR_MEM_STEP("icons and page");
  fepor_options_write_guide();
  fepor_textures_start(INFO.cachePath);
  fepor_options_apply_initial();
  fepor_window_started();
  fepor_textures_frame();
  FEPOR_MEM_STEP("options applied and textures");
#ifdef _WIN32
  if (BACKGROUND && aurora_get_window() != NULL) {
    SDL_Window *WINDOW = aurora_get_window();
    int WINDOW_X;
    int WINDOW_Y;
    if (SDL_GetWindowPosition(WINDOW, &WINDOW_X, &WINDOW_Y)) {
      printf("fepor: background window at (%d,%d), desktop right %d, focused %d\n",
             WINDOW_X, WINDOW_Y, DESKTOP_RIGHT, (SDL_GetWindowFlags(WINDOW) & SDL_WINDOW_INPUT_FOCUS) != 0);
    }
  }
#endif
  printf("fepor: Aurora up, window %ux%u\n", INFO.windowSize.width, INFO.windowSize.height);
  int RESULT = 1;
  if (!aurora_dvd_open(ISO)) {
    fprintf(stderr, "fepor: aurora_dvd_open failed for %s\n", ISO);
    snprintf(ERR_MSG, sizeof(ERR_MSG), "This is no disc image, or it is damaged:\n%.400s", ISO);
    if (DISC_SOURCE == FEPOR_DISC_SAVED) {
      fepor_disc_clear_saved(ACTIVE_USER_DIR);
    }
  } else {
    FEPOR_MEM_STEP("disc opened");
    fepor_disc_direct_open(ISO);
    FEPOR_MEM_STEP("disc files");
    char LAST_FILE[128] = "";
    const DVDDiskID *ID = DVDGetCurrentDiskID();
    printf("fepor: disc open %.4s%.2s\n", ID->gameName, ID->company);
    if (memcmp(ID->gameName, "GFEP", 4) == 0 && memcmp(ID->company, "01", 2) == 0) {
      if (!fepor_disc_complete(LAST_FILE, sizeof(LAST_FILE))) {
        snprintf(ERR_MSG, sizeof(ERR_MSG), "The disc image is incomplete, its last file %s can't be read. Copy it again:\n%.300s", LAST_FILE, ISO);
        fprintf(stderr, "fepor: %s\n", ERR_MSG);
        if (DISC_SOURCE == FEPOR_DISC_SAVED) {
          fepor_disc_clear_saved(ACTIVE_USER_DIR);
        }
      } else if (!fepor_dol_data_load(DOL, ERR_MSG, sizeof(ERR_MSG))) {
        if (DISC_SOURCE == FEPOR_DISC_SAVED) {
          fepor_disc_clear_saved(ACTIVE_USER_DIR);
        }
      } else {
        if (DISC_SOURCE == FEPOR_DISC_PICKED || DRAGGED_ISO) {
          fepor_disc_save(ACTIVE_USER_DIR, ISO);
        }
        fepor_disc_watch(1, INTERACTIVE);
        OSInit();
        port_mem1 = OSPhysicalToCached(0);
        memcpy(port_mem1, ID->gameName, sizeof(ID->gameName));
        memcpy(port_mem1 + sizeof(ID->gameName), ID->company, sizeof(ID->company));
        WINDOW_THREAD = SDL_GetCurrentThreadID();
        START = SDL_GetTicksNS();
        MAIN_FIBER = fepor_fiber_from_thread();
        if (!MAIN_FIBER) {
          fputs("fepor: cannot prepare window thread for VI workers\n", stderr);
        } else {
          if (fepor_begin_game_frame()) {
            FEPOR_MEM_STEP("OSInit and the first aurora frame");
            fepor_run_constructors();
            FEPOR_MEM_STEP("the game's constructors");
            puts("fepor: game main entered");
            fe9_main();
          }
          fepor_interp_abort();
          if (FRAME_OPEN) {
            aurora_end_frame();
          }
          for (int i = 0; i < SDL_arraysize(RETRACE_THREADS); i++) {
            if (RETRACE_THREADS[i].FIBER) {
              fepor_fiber_delete(RETRACE_THREADS[i].FIBER);
            }
          }
          fepor_fiber_to_thread();
          RESULT = 0;
        }
      }
    } else {
      snprintf(ERR_MSG, sizeof(ERR_MSG),
               "Expected Fire Emblem: Path of Radiance (GFEP01 / PAL), got %.4s%.2s:\n%.300s",
               ID->gameName, ID->company, ISO);
      fprintf(stderr, "fepor: expected the GFEP01 game disc. %s\n", ERR_MSG);
      if (DISC_SOURCE == FEPOR_DISC_SAVED) {
        fepor_disc_clear_saved(ACTIVE_USER_DIR);
      }
    }
    fepor_disc_watch(0, 0);
    fepor_page_shutdown();
    aurora_dvd_close();
    fepor_disc_direct_close();
  }
  fepor_options_close();
  fepor_perf_shutdown_write();
  fepor_audio_shutdown();
  aurora_shutdown();
  if (ERR_MSG[0] && INTERACTIVE) {
    fepor_disc_error_box(ERR_MSG);
  }
  fepor_textures_shutdown();
  fepor_runtime_shutdown();
  if (fepor_speed_enabled()) {
    const double PLAYED = (double)(SDL_GetTicksNS() - START) / 1.0e9;
    printf("fepor: speed report %llu ticks, %u frames, %.2f s of play for %.2f s of game time, %.1f ticks per second\n",
           fepor_tick_count(), FRAMES, PLAYED, (double)fepor_tick_ns() / 1.0e9,
           PLAYED > 0 ? (double)fepor_tick_count() / PLAYED : 0.0);
    printf("fepor: speed split begin_frame %.2f s, end_frame %.2f s, retrace wait %.2f s\n", NS_BEGIN / 1.0e9,
           NS_PRESENT / 1.0e9, NS_IDLE / 1.0e9);
  }
  printf("fepor: game frames %u\n", FRAMES);
  return RESULT;
}
