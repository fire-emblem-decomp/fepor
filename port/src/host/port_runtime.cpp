#include "game/port_runtime.h"
#include "game/port_audio.h"
#include "game/port_boot.h"
#include "game/port_clock.h"
#include "game/port_controls.h"
#include "game/port_disc_direct.h"
#include "game/port_ledger.h"
#include "game/port_asan.h"
#include "game/port_monkey.h"
#include "game/port_sound_list.h"
#include "m2c/port.h"
#include "game/port_late_free.h"
#include "game/port_mem.h"
#include "game/port_perf.h"
#include "game/port_platform.h"
#include "game/port_texobj.h"

#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_timer.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "m2c/port.h"
#include "game/map/game_state.h"
#include "game/map/phase_banner_script.h"
#include "game/save/file_menu_script.h"
#include "game/unit/unit_record.h"
#include "game/map/target_list.h"
#include "game/system/arena_heaps.h"
#include "game/system/pad_record.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <tlhelp32.h>
#else
#include <execinfo.h>
#endif

bool fepor_capture_png(SDL_Window *WINDOW, const char *PATH);
#ifdef _WIN32
void fepor_capture_flush();
#endif

extern "C" u8 *ARENA_BEGIN;
extern "C" u8 *ARENA_END;

extern "C" void fepor_state_milestone(const char *MESSAGE);
extern "C" bool fepor_mr1_fixture(const char *NAME);
extern "C" bool fepor_ts3_seed(void);

namespace {

struct InputEvent {
  unsigned int FRAME;
  u16 BUTTONS;
  std::string MILESTONE;
  std::string CAPTURE;
  std::string UNTIL;
  std::string FIXTURE;
};

struct Button {
  const char *NAME;
  u16 MASK;
};

constexpr Button BUTTONS[] = {
  {"A", PAD_BUTTON_A}, {"B", PAD_BUTTON_B}, {"X", PAD_BUTTON_X}, {"Y", PAD_BUTTON_Y},
  {"START", PAD_BUTTON_START}, {"UP", PAD_BUTTON_UP}, {"DOWN", PAD_BUTTON_DOWN},
  {"LEFT", PAD_BUTTON_LEFT}, {"RIGHT", PAD_BUTTON_RIGHT}, {"Z", PAD_TRIGGER_Z},
  {"L", PAD_TRIGGER_L}, {"R", PAD_TRIGGER_R}
};

const char *CAPTURE_DIR;
unsigned int CAPTURE_EVERY;
unsigned int FRAME;
// the names in the process log come from the pdb, which is half a gigabyte. a player's run neither loads it nor writes the log.
// test runs do, and FEPOR_LOG_PROCS=1 or 0 forces either
bool NAME_PROCESSES;
std::vector<InputEvent> INPUT_EVENTS;
std::unordered_map<std::string, unsigned int> INPUT_MILESTONES;
std::unordered_set<std::string> INPUT_PROC_ANCHORS;
// a script that plays several battles waits for "fepor: battle <n> start" or "end", logged only when it names one
bool INPUT_BATTLE_ANCHORS;
unsigned int BATTLES;
std::vector<std::string> INPUT_CAPTURES;
size_t NEXT_INPUT;
bool INPUT_ENABLED;
std::string PENDING_INPUT_ANCHOR;
// FEPOR_LIVE_INPUT names a file of "frame hexmask" lines that is re-read while the game runs, so a test driver can queue
// pad presses from what it sees. FEPOR_PHASE_CAPTURE=1 captures the first banner of each side every 6 frames from 8 to 128 frames after it starts
const char *LIVE_INPUT_PATH;
size_t NEXT_LIVE_INPUT;
unsigned int LIVE_POLL_FRAME;
std::vector<InputEvent> LIVE_INPUT_EVENTS;
bool PHASE_CAPTURE;
unsigned int PHASE_START;
unsigned int PHASE_NUMBER;
bool PHASE_SEEN[2];
bool TITLE_STARTED;
bool MAP_CAPTURE_SCHEDULED;
std::unordered_set<std::string> CAPTURED_MAPS;
const void *BATTLE_PROC;
bool BATTLE_CAPTURE_SCHEDULED;
bool HEAP_CHECK;
std::atomic_uint HEAP_FRAME;
struct HeapEvent {
  const Blk8032AB88 *BLOCK;
  void *STACK[8];
  unsigned int DEPTH;
  unsigned int WHEN;
};

struct HeapHistory {
  HeapEvent ALLOC;
  HeapEvent FREE;
};

std::mutex HEAP_HISTORY_MUTEX;
std::unordered_map<const Blk8032AB88 *, HeapHistory> HEAP_HISTORY;
HeapEvent LAST_ALLOC;
HeapEvent LAST_FREE;
struct PendingCapture {
  std::string NAME;
  Uint64 DUE;
};

std::vector<PendingCapture> MILESTONES;

// the clock milestone delays count in: game ticks while the clock is ticked, else the real clock
Uint64 game_ns() {
  return fepor_game_ns();
}

// a ticked run stops itself once the route's last capture is written, where a normal run waits for the driver to see
// the file and close the window, which a fast game would overshoot by hundreds of ticks
const char *STOP_CAPTURE = std::getenv("FEPOR_STOP_CAPTURE");

#ifdef _WIN32
HANDLE SYMBOL_PROCESS;

void init_symbols() {
  if (!SYMBOL_PROCESS) {
    HANDLE PROCESS = GetCurrentProcess();
    if (DuplicateHandle(PROCESS, PROCESS, PROCESS, &SYMBOL_PROCESS, 0, FALSE, DUPLICATE_SAME_ACCESS) &&
        !SymInitialize(SYMBOL_PROCESS, nullptr, TRUE)) {
      CloseHandle(SYMBOL_PROCESS);
      SYMBOL_PROCESS = nullptr;
    }
  }
}

// prints the stack of every other thread, for a game that stops drawing frames
void dump_thread_stacks() {
  init_symbols();
  if (!SYMBOL_PROCESS) {
    return;
  }
  const DWORD SELF = GetCurrentThreadId();
  {
    unsigned long OWNER = 0;
    void *OWNER_PC = nullptr;
    fepor_lock_owner(&OWNER, &OWNER_PC);
    alignas(SYMBOL_INFO) unsigned char STORAGE[sizeof(SYMBOL_INFO) + MAX_SYM_NAME] = {};
    SYMBOL_INFO *SYMBOL = reinterpret_cast<SYMBOL_INFO *>(STORAGE);
    SYMBOL->SizeOfStruct = sizeof(*SYMBOL);
    SYMBOL->MaxNameLen = MAX_SYM_NAME;
    DWORD64 OFFSET = 0;
    const bool NAMED = OWNER && SymFromAddr(SYMBOL_PROCESS, reinterpret_cast<DWORD64>(OWNER_PC), &OFFSET, SYMBOL);
    std::printf("fepor: stall scheduler lock owner thread %lu from %s+0x%llx\n", OWNER,
                NAMED ? SYMBOL->Name : "none", static_cast<unsigned long long>(OFFSET));
    fepor_sched_dump();
    fepor_cache_dump();
  }
  HANDLE SNAPSHOT = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (SNAPSHOT == INVALID_HANDLE_VALUE) {
    return;
  }
  THREADENTRY32 ENTRY{};
  ENTRY.dwSize = sizeof(ENTRY);
  for (BOOL MORE = Thread32First(SNAPSHOT, &ENTRY); MORE; MORE = Thread32Next(SNAPSHOT, &ENTRY)) {
    if (ENTRY.th32OwnerProcessID != GetCurrentProcessId() || ENTRY.th32ThreadID == SELF) {
      continue;
    }
    HANDLE THREAD = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE,
                               ENTRY.th32ThreadID);
    if (!THREAD) {
      continue;
    }
    if (SuspendThread(THREAD) != static_cast<DWORD>(-1)) {
      alignas(16) CONTEXT CONTEXT_COPY{};
      CONTEXT_COPY.ContextFlags = CONTEXT_FULL;
      if (GetThreadContext(THREAD, &CONTEXT_COPY)) {
        std::printf("fepor: stall thread %lu\n", static_cast<unsigned long>(ENTRY.th32ThreadID));
        STACKFRAME64 FRAME_RECORD{};
        FRAME_RECORD.AddrPC.Offset = CONTEXT_COPY.Rip;
        FRAME_RECORD.AddrFrame.Offset = CONTEXT_COPY.Rbp;
        FRAME_RECORD.AddrStack.Offset = CONTEXT_COPY.Rsp;
        FRAME_RECORD.AddrPC.Mode = FRAME_RECORD.AddrFrame.Mode = FRAME_RECORD.AddrStack.Mode = AddrModeFlat;
        for (int i = 0; i < 24 && FRAME_RECORD.AddrPC.Offset; i++) {
          alignas(SYMBOL_INFO) unsigned char STORAGE[sizeof(SYMBOL_INFO) + MAX_SYM_NAME] = {};
          SYMBOL_INFO *SYMBOL = reinterpret_cast<SYMBOL_INFO *>(STORAGE);
          SYMBOL->SizeOfStruct = sizeof(*SYMBOL);
          SYMBOL->MaxNameLen = MAX_SYM_NAME;
          DWORD64 OFFSET = 0;
          if (SymFromAddr(SYMBOL_PROCESS, FRAME_RECORD.AddrPC.Offset, &OFFSET, SYMBOL)) {
            std::printf("fepor: stall   #%02d %s+0x%llx\n", i, SYMBOL->Name, static_cast<unsigned long long>(OFFSET));
          } else {
            std::printf("fepor: stall   #%02d 0x%llx\n", i, static_cast<unsigned long long>(FRAME_RECORD.AddrPC.Offset));
          }
          if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, SYMBOL_PROCESS, THREAD, &FRAME_RECORD, &CONTEXT_COPY, nullptr,
                           SymFunctionTableAccess64, SymGetModuleBase64, nullptr)) {
            break;
          }
        }
      }
      ResumeThread(THREAD);
    }
    CloseHandle(THREAD);
  }
  CloseHandle(SNAPSHOT);
}
#else
// prints the scheduler state and the stack of every other thread, for a game that stops drawing frames
void dump_thread_stacks() {
  fepor_sched_dump();
  fepor_cache_dump();
  fepor_dump_stacks();
}
#endif

// test runs (FEPOR_WINDOW=background) and FEPOR_STALL_DUMP show where every thread is when no frame completes for 15 seconds
void watch_for_stall() {
  std::thread([] {
    unsigned int LAST = FRAME;
    unsigned int QUIET = 0;
    for (;;) {
      std::this_thread::sleep_for(std::chrono::seconds(1));
      const unsigned int NOW = *reinterpret_cast<volatile unsigned int *>(&FRAME);
      if (NOW != LAST) {
        LAST = NOW;
        QUIET = 0;
        continue;
      }
      QUIET++;
      if (QUIET == 15 || (QUIET > 15 && QUIET % 60 == 0)) {
        std::printf("fepor: stall no frame for %u seconds at frame %u\n", QUIET, NOW);
        dump_thread_stacks();
        std::fflush(stdout);
      }
    }
  }).detach();
}

void record_heap_event(const Blk8032AB88 *BLOCK, bool ALLOC) {
  HeapEvent EVENT{};
  EVENT.BLOCK = BLOCK;
  EVENT.WHEN = HEAP_FRAME.load(std::memory_order_relaxed);
#ifdef _WIN32
  EVENT.DEPTH = CaptureStackBackTrace(1, 8, EVENT.STACK, nullptr);
#else
  EVENT.DEPTH = static_cast<unsigned int>(backtrace(EVENT.STACK, 8));
#endif
  std::lock_guard<std::mutex> LOCK(HEAP_HISTORY_MUTEX);
  HeapHistory &HISTORY = HEAP_HISTORY[BLOCK];
  if (ALLOC) {
    LAST_ALLOC = HISTORY.ALLOC = EVENT;
  } else {
    LAST_FREE = HISTORY.FREE = EVENT;
  }
}

void print_heap_event(const char *LABEL, const HeapEvent &EVENT) {
  std::fprintf(stderr, "fepor: last heap %s %p (frame %u)", LABEL,
               static_cast<const void *>(EVENT.BLOCK), EVENT.WHEN);
  for (unsigned int i = 0; i < EVENT.DEPTH; ++i) {
    char NAME[512];
    unsigned long long OFFSET;
    if (fepor_symbol_lookup(EVENT.STACK[i], NAME, sizeof(NAME), &OFFSET)) {
      std::fprintf(stderr, " %s+0x%llx", NAME, OFFSET);
      continue;
    }
    std::fprintf(stderr, " %p", EVENT.STACK[i]);
  }
  std::fputc('\n', stderr);
}

[[noreturn]] void heap_error(const char *REASON, const Heap8032AB88 *HEAP, const Blk8032AB88 *BLOCK) {
  std::fprintf(stderr, "fepor: heap check failed at frame %u: %s (heap %p, block %p)\n",
               HEAP_FRAME.load(std::memory_order_relaxed), REASON, static_cast<const void *>(HEAP),
               static_cast<const void *>(BLOCK));
  {
    std::lock_guard<std::mutex> LOCK(HEAP_HISTORY_MUTEX);
    const auto HISTORY = HEAP_HISTORY.find(BLOCK);
    if (HISTORY != HEAP_HISTORY.end()) {
      if (HISTORY->second.ALLOC.BLOCK) print_heap_event("allocation of this block", HISTORY->second.ALLOC);
      if (HISTORY->second.FREE.BLOCK) print_heap_event("free of this block", HISTORY->second.FREE);
    } else {
      print_heap_event("allocation", LAST_ALLOC);
      print_heap_event("free", LAST_FREE);
    }
  }
#ifdef _WIN32
  RaiseException(0xE0000001, EXCEPTION_NONCONTINUABLE, 0, nullptr);
#endif
  std::abort();
}

bool check_heap_list(const Heap8032AB88 *HEAP, const Blk8032AB88 *BLOCK, bool USED,
                     const Blk8032AB88 *TARGET, size_t &REMAINING) {
  const uintptr_t BEGIN = reinterpret_cast<uintptr_t>(HEAP) + HEAP8032AB88_HEADER;
  const uintptr_t END = reinterpret_cast<uintptr_t>(HEAP) + HEAP->size;
  const Blk8032AB88 *PREV = nullptr;
  bool FOUND = false;
  for (; BLOCK; BLOCK = BLOCK->next) {
    const uintptr_t ADDRESS = reinterpret_cast<uintptr_t>(BLOCK);
    if (ADDRESS < BEGIN || ADDRESS > END - BLK8032AB88_HEADER ||
        ADDRESS % HEAP8032AB88_ALIGNMENT != 0) {
      heap_error("block link outside its heap", HEAP, BLOCK);
    }
    const size_t SIZE = USED && static_cast<s32>(BLOCK->size) < 0 ? 0u - BLOCK->size : BLOCK->size;
    if (BLOCK->prev != PREV || (USED && BLOCK->owner != HEAP) ||
        SIZE < BLK8032AB88_HEADER || SIZE > END - ADDRESS || SIZE > REMAINING ||
        SIZE % HEAP8032AB88_ALIGNMENT != 0) {
      std::fprintf(stderr, "fepor: block prev %p next %p size 0x%08x owner %p, expected prev %p\n",
                   static_cast<void *>(BLOCK->prev), static_cast<void *>(BLOCK->next), BLOCK->size,
                   static_cast<void *>(BLOCK->owner), static_cast<const void *>(PREV));
      heap_error("invalid block header", HEAP, BLOCK);
    }
    REMAINING -= SIZE;
    FOUND |= BLOCK == TARGET;
    PREV = BLOCK;
  }
  return FOUND;
}

void check_heaps(const Blk8032AB88 *TARGET) {
  const uintptr_t LO = reinterpret_cast<uintptr_t>(ARENA_BEGIN);
  const uintptr_t HI = reinterpret_cast<uintptr_t>(ARENA_END);
  bool FOUND = false;
  for (const Heap8032AB88 *HEAP : ARENA_HEAPS) {
    if (!HEAP) {
      continue;
    }
    const uintptr_t BASE = reinterpret_cast<uintptr_t>(HEAP);
    if (BASE < LO || BASE >= HI || HI - BASE < HEAP8032AB88_HEADER ||
        HEAP->size < HEAP8032AB88_HEADER || static_cast<size_t>(HEAP->size) > HI - BASE) {
      heap_error("heap outside the arena", HEAP, nullptr);
    }
    size_t REMAINING = HEAP->size - HEAP8032AB88_HEADER;
    FOUND |= check_heap_list(HEAP, HEAP->used, true, TARGET, REMAINING);
    check_heap_list(HEAP, HEAP->free, false, nullptr, REMAINING);
    if (REMAINING) {
      heap_error("block sizes leave a gap", HEAP, nullptr);
    }
  }
  if (TARGET && !FOUND) {
    heap_error("free of a block absent from all used lists", nullptr, TARGET);
  }
}

bool read_input(const char *PATH) {
  std::ifstream FILE(std::filesystem::u8path(PATH));
  if (!FILE) {
    std::fprintf(stderr, "fepor: cannot open input script %s\n", PATH);
    return false;
  }

  std::string LINE;
  std::string UNTIL;
  unsigned int LINE_NUMBER = 0;
  while (std::getline(FILE, LINE)) {
    ++LINE_NUMBER;
    const size_t COMMENT = LINE.find('#');
    if (COMMENT != std::string::npos) LINE.resize(COMMENT);
    const size_t START = LINE.find_first_not_of(" \t\r\v\f");
    if (START == std::string::npos) {
      continue;
    }
    LINE.erase(0, START);
    if (LINE == "@until" || LINE.compare(0, 7, "@until ") == 0) {
      UNTIL = LINE.size() > 7 ? LINE.substr(7) : "";
      continue;
    }
    std::string MILESTONE;
    if (LINE.compare(0, 7, "@after ") == 0) {
      const size_t OFFSET = LINE.rfind(" +");
      if (OFFSET == std::string::npos || OFFSET <= 7) {
        std::fprintf(stderr, "fepor: expected @after milestone +frames and buttons at %s:%u\n", PATH, LINE_NUMBER);
        return false;
      }
      MILESTONE = LINE.substr(7, OFFSET - 7);
      LINE.erase(0, OFFSET + 2);
    }
    std::istringstream ROW(LINE);
    unsigned long long NUMBER;
    std::string NAME;
    const bool PREVIOUS = !INPUT_EVENTS.empty() && INPUT_EVENTS.back().MILESTONE == MILESTONE;
    if (!(ROW >> NUMBER) || NUMBER > std::numeric_limits<unsigned int>::max() ||
        (PREVIOUS && INPUT_EVENTS.back().FRAME >= NUMBER) ||
        (MILESTONE.empty() && !INPUT_EVENTS.empty() && !PREVIOUS) || !(ROW >> NAME)) {
      std::fprintf(stderr, "fepor: expected increasing frame number or milestone offset and buttons at %s:%u\n", PATH, LINE_NUMBER);
      return false;
    }
    u16 MASK = 0;
    std::string CAPTURE;
    std::string FIXTURE;
    if (NAME == "CAPTURE") {
      if (!(ROW >> CAPTURE) || CAPTURE.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-_") != std::string::npos ||
          (ROW >> NAME) || MILESTONE.empty() || !CAPTURE_DIR) {
        std::fprintf(stderr, "fepor: expected a milestone and capture name at %s:%u\n", PATH, LINE_NUMBER);
        return false;
      }
    } else if (NAME == "TS3_SEED") {
      if ((ROW >> NAME) || MILESTONE.empty()) {
        std::fprintf(stderr, "fepor: expected a milestone for ts3 seed at %s:%u\n", PATH, LINE_NUMBER);
        return false;
      }
      FIXTURE = "ts3-seed";
    } else if (NAME == "SOUND_LIST" && !MILESTONE.empty()) {
      FIXTURE = "sound-list";
    } else if (NAME == "MR1_FIXTURE") {
      if (!(ROW >> FIXTURE) || (ROW >> NAME) || MILESTONE.empty()) {
        std::fprintf(stderr, "fepor: expected a milestone and mr1 fixture name at %s:%u\n", PATH, LINE_NUMBER);
        return false;
      }
    } else if (NAME == "NONE") {
      ROW >> std::ws;
      if (!ROW.eof()) {
        std::fprintf(stderr, "fepor: NONE must stand alone at %s:%u\n", PATH, LINE_NUMBER);
        return false;
      }
    } else {
      do {
        bool FOUND = false;
        for (const Button &ENTRY : BUTTONS) {
          if (NAME == ENTRY.NAME) {
            MASK |= ENTRY.MASK;
            FOUND = true;
            break;
          }
        }
        if (!FOUND) {
          std::fprintf(stderr, "fepor: unknown button %s at %s:%u\n", NAME.c_str(), PATH, LINE_NUMBER);
          return false;
        }
      } while (ROW >> NAME);
    }
    if (MILESTONE.compare(0, 20, "fepor: proc started ") == 0 ||
        MILESTONE.compare(0, 18, "fepor: proc ended ") == 0) {
      INPUT_PROC_ANCHORS.insert(MILESTONE);
    }
    if (MILESTONE.compare(0, 14, "fepor: battle ") == 0 && MILESTONE.size() > 14 && MILESTONE[14] >= '0' && MILESTONE[14] <= '9') {
      INPUT_BATTLE_ANCHORS = true;
    }
    INPUT_EVENTS.push_back({static_cast<unsigned int>(NUMBER), MASK, MILESTONE, CAPTURE, UNTIL, FIXTURE});
  }
  return FILE.eof();
}

void capture(const char *NAME) {
  if (CAPTURE_DIR) {
    std::string PATH = std::string(CAPTURE_DIR) + "/" + NAME + ".png";
    if (fepor_capture_png(aurora_get_window(), PATH.c_str())) {
      std::printf("fepor: capture frame %u %s\n", FRAME, NAME);
    } else {
      std::fprintf(stderr, "fepor: capture failed at frame %u for %s\n", FRAME, NAME);
    }
  }
}

void log_milestone(const char *MESSAGE) {
  std::puts(MESSAGE);
  std::printf("fepor: milestone tick %u frame %u %s\n", VIGetRetraceCount(), FRAME, MESSAGE);
  if (LIVE_INPUT_PATH) std::printf("fepor: live milestone %u %s\n", FRAME, MESSAGE);
  if (INPUT_ENABLED) INPUT_MILESTONES.emplace(MESSAGE, FRAME);
  fepor_monkey_milestone(MESSAGE);
  fepor_perf_mark_set(MESSAGE);
  FEPOR_MEM_ROW(MESSAGE);
  fepor_state_milestone(MESSAGE);
}

void log_battle_number(const char *POINT) {
  if (INPUT_BATTLE_ANCHORS) log_milestone(("fepor: battle " + std::to_string(BATTLES) + " " + POINT).c_str());
}

// the script's buttons go to the virtual pad, or to the test controller (FEPOR_TEST_PAD) when one is switched on
void set_test_buttons(unsigned int MASK) {
  if (fepor_controls_test_buttons(MASK)) return;
  PADStatus STATUS{};
  STATUS.button = static_cast<u16>(MASK);
  PADSetVirtualStatus(0, &STATUS);
}

void poll_live_input() {
  if (!LIVE_INPUT_PATH) return;
  if (FRAME >= LIVE_POLL_FRAME) {
    LIVE_POLL_FRAME = FRAME + 15;
    std::ifstream FILE(std::filesystem::u8path(LIVE_INPUT_PATH));
    unsigned int WHEN, MASK;
    size_t READ = 0;
    while (FILE >> std::dec >> WHEN >> std::hex >> MASK) {
      if (READ++ >= LIVE_INPUT_EVENTS.size()) {
        LIVE_INPUT_EVENTS.push_back({WHEN, static_cast<u16>(MASK), {}, {}, {}, {}});
      }
    }
  }
  while (NEXT_LIVE_INPUT < LIVE_INPUT_EVENTS.size()) {
    const InputEvent &EVENT = LIVE_INPUT_EVENTS[NEXT_LIVE_INPUT];
    if (FRAME < EVENT.FRAME) break;
    NEXT_LIVE_INPUT++;
    PADStatus STATUS{};
    STATUS.button = EVENT.BUTTONS;
    PADSetVirtualStatus(0, &STATUS);
    std::printf("fepor: live input frame %u buttons 0x%04x\n", FRAME, unsigned(EVENT.BUTTONS));
  }
}

unsigned int LIVE_STATE_AT;

void log_live_state() {
  if (!LIVE_INPUT_PATH || (FRAME % 120 != 0 && FRAME != LIVE_STATE_AT) || CAPTURED_MAPS.empty()) return;
  std::printf("fepor: live state frame %u chapter %u turn %d phase %u cursor %.1f,%.1f", FRAME,
              unsigned(lbl_8033A708.CHAPTER), int(lbl_8033A708.TURN), unsigned(lbl_8033A708.PHASE),
              double(lbl_8033A708.GRID_X), double(lbl_8033A708.GRID_Y));
  std::printf(" slots %d list %d", int(lbl_8033A708.F544), int(lbl_802F99C0.count));
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const auto &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON || !UNIT.GROUP || !UNIT.HP) continue;
    std::printf(" %u:%u@%d,%d/%d:%x", i + 1, unsigned(UNIT.GROUP->FACTION),
                int(UNIT.X), int(UNIT.Y), int(UNIT.HP), unsigned(UNIT.FLAGS));
  }
  std::putchar('\n');
}

}

int fepor_runtime_init(const char *DIR, unsigned int EVERY, const char *SCRIPT) {
  if (DIR) {
    if (!SDL_CreateDirectory(DIR)) {
      std::fprintf(stderr, "fepor: cannot create capture directory %s: %s\n", DIR, SDL_GetError());
      return 0;
    }
  }
  {
    const char *WINDOW_MODE = std::getenv("FEPOR_WINDOW");
    if ((WINDOW_MODE && std::strcmp(WINDOW_MODE, "background") == 0) || std::getenv("FEPOR_STALL_DUMP")) {
      watch_for_stall();
    }
  }
  {
    const char *WINDOW_MODE = std::getenv("FEPOR_WINDOW");
    const char *VALUE = std::getenv("FEPOR_LOG_PROCS");
    NAME_PROCESSES = VALUE ? VALUE[0] == '1' : DIR || SCRIPT || (WINDOW_MODE && std::strcmp(WINDOW_MODE, "background") == 0);
  }
  CAPTURE_DIR = DIR;
  CAPTURE_EVERY = EVERY;
  LIVE_INPUT_PATH = std::getenv("FEPOR_LIVE_INPUT");
  if (LIVE_INPUT_PATH && !*LIVE_INPUT_PATH) LIVE_INPUT_PATH = nullptr;
  const char *PHASE_ENV = std::getenv("FEPOR_PHASE_CAPTURE");
  PHASE_CAPTURE = PHASE_ENV && std::strcmp(PHASE_ENV, "1") == 0;
  const char *CHECK_HEAP = SDL_getenv("FEPOR_HEAP_CHECK");
  HEAP_CHECK = CHECK_HEAP && SDL_strcmp(CHECK_HEAP, "1") == 0;
  INPUT_ENABLED = SCRIPT != nullptr;
  if (INPUT_ENABLED) {
    if (!read_input(SCRIPT)) {
      return 0;
    }
    // a script that restarts the game with b, x and start is read again by the new process, which must not restart too
    if (const char *RESET = std::getenv("FEPOR_RESET_CODE"); RESET && *RESET) {
      const u16 RESTART = PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_START;
      for (InputEvent &EVENT : INPUT_EVENTS) {
        if (EVENT.BUTTONS == RESTART) EVENT.BUTTONS = 0;
      }
      std::printf("fepor: started again with reset code %s\n", RESET);
    }
    if (INPUT_EVENTS.empty() || INPUT_EVENTS.front().FRAME != 0 || !INPUT_EVENTS.front().MILESTONE.empty()) {
      INPUT_EVENTS.insert(INPUT_EVENTS.begin(), {0, 0, {}, {}, {}, {}});
    }
  }
  return 1;
}

extern "C" void port_heap_lock_report(void);

void fepor_runtime_shutdown(void) {
  port_heap_lock_report();
#ifdef _WIN32
  fepor_capture_flush();
  if (SYMBOL_PROCESS) {
    SymCleanup(SYMBOL_PROCESS);
    CloseHandle(SYMBOL_PROCESS);
  }
#endif
}

// FEPOR_PERF_LOG=N prints Aurora's draw, pipeline and texture upload counts every N frames
static void log_perf(unsigned int CURRENT) {
  static const unsigned int EVERY = [] {
    const char *VALUE = std::getenv("FEPOR_PERF_LOG");
    return VALUE ? static_cast<unsigned int>(std::strtoul(VALUE, nullptr, 10)) : 0u;
  }();
  static AuroraStats LAST{};
  static unsigned int UPLOADS;
  static unsigned long long UPLOAD_BYTES;
  static unsigned int DRAWS;
  static unsigned int MERGED;
  static Uint64 LAST_NS;
  static Uint64 LONGEST_NS;
  if (!EVERY) {
    return;
  }
  const Uint64 NOW_NS = SDL_GetTicksNS();
  if (LAST_NS && NOW_NS - LAST_NS > LONGEST_NS) {
    LONGEST_NS = NOW_NS - LAST_NS;
  }
  LAST_NS = NOW_NS;
  const AuroraStats *STATS = aurora_get_stats();
  DRAWS += STATS->drawCallCount;
  MERGED += STATS->mergedDrawCallCount;
  if (STATS->lastTextureUploadSize) {
    UPLOADS++;
    UPLOAD_BYTES += STATS->lastTextureUploadSize;
  }
  if (CURRENT % EVERY == 0) {
    std::printf("fepor: perf frame %u draws/frame %.1f merged/frame %.1f pipelines created +%u queued +%u "
                "frames with uploads %u upload bytes %llu fps %.1f longest frame %.1f ms\n", CURRENT,
                static_cast<double>(DRAWS) / EVERY, static_cast<double>(MERGED) / EVERY,
                STATS->createdPipelines - LAST.createdPipelines, STATS->queuedPipelines - LAST.queuedPipelines,
                UPLOADS, UPLOAD_BYTES, aurora_get_fps(), static_cast<double>(LONGEST_NS) / 1.0e6);
    LAST = *STATS;
    LONGEST_NS = 0;
    DRAWS = MERGED = UPLOADS = 0;
    UPLOAD_BYTES = 0;
  }
}

void fepor_runtime_frame(unsigned int CURRENT) {
  FRAME = CURRENT;
  fepor_controls_frame(CURRENT, PAD_STATUSES[0].button);
  log_perf(CURRENT);
  fepor_cache_probe(CURRENT);
  static const bool SCHED_LOG = std::getenv("FEPOR_SCHED_LOG") != nullptr;
  if (SCHED_LOG && CURRENT % 600 == 0) {
    std::printf("fepor: sched frame %u\n", CURRENT);
    fepor_sched_dump();
  }
  if (PHASE_START) {
    const unsigned int ELAPSED = FRAME - PHASE_START;
    if (ELAPSED >= 8 && ELAPSED <= 128 && ELAPSED % 6 == 2) {
      char NAME[32];
      std::snprintf(NAME, sizeof(NAME), "phase-%u-%03u", PHASE_NUMBER, ELAPSED);
      capture(NAME);
    }
  }
  log_live_state();
  if (LIVE_INPUT_PATH) {
    static int LAST_SLOTS = -1;
    static int LAST_LIST = -1;
    const int SLOTS = lbl_8033A708.F544;
    const int LIST = lbl_802F99C0.count;
    if (SLOTS != LAST_SLOTS || LIST != LAST_LIST) {
      std::printf("fepor: live slots frame %u slots %d list %d\n", FRAME, SLOTS, LIST);
      LAST_SLOTS = SLOTS;
      LAST_LIST = LIST;
    }
  }
  if (HEAP_CHECK) {
    HEAP_FRAME.store(CURRENT, std::memory_order_relaxed);
    check_heaps(nullptr);
  }
  if (CAPTURE_EVERY && FRAME % CAPTURE_EVERY == 0) {
    char NAME[32];
    std::snprintf(NAME, sizeof(NAME), "frame-%08u", FRAME);
    capture(NAME);
  }
  for (const auto &NAME : INPUT_CAPTURES) {
    log_milestone(("fepor: replay checkpoint " + NAME).c_str());
    if (fepor_ledger_on) fepor_ledger_step(("at " + NAME).c_str());
    capture(NAME.c_str());
    if (STOP_CAPTURE && NAME == STOP_CAPTURE) {
      std::printf("fepor: stop after capture %s at tick %llu\n", NAME.c_str(), fepor_tick_count());
      fepor_request_exit();
    }
  }
  INPUT_CAPTURES.clear();
  const Uint64 NOW = game_ns();
  for (auto ENTRY = MILESTONES.begin(); ENTRY != MILESTONES.end();) {
    if (NOW >= ENTRY->DUE) {
      capture(ENTRY->NAME.c_str());
      ENTRY = MILESTONES.erase(ENTRY);
    } else {
      ++ENTRY;
    }
  }
}

// a block taken from the end of its heap keeps its size negated
static unsigned int block_bytes(const Blk8032AB88 *BLOCK) {
  const u32 SIZE = BLOCK->size;
  return static_cast<s32>(SIZE) < 0 ? 0u - SIZE : SIZE;
}

void fepor_heap_allocated(const Blk8032AB88 *BLOCK) {
  fepor_texture_memory_taken(BLOCK, block_bytes(BLOCK));
  fepor_asan_block_used(BLOCK);
  if (HEAP_CHECK) {
    record_heap_event(BLOCK, true);
  }
}

void fepor_heap_freeing(const Blk8032AB88 *BLOCK) {
  fepor_texture_memory_freed(BLOCK, block_bytes(BLOCK));
  if (HEAP_CHECK) {
    check_heaps(BLOCK);
    record_heap_event(BLOCK, false);
  }
  fepor_asan_block_freed(BLOCK);
}

void fepor_input_anchor_next_poll(const char *MESSAGE) {
  if (INPUT_ENABLED) PENDING_INPUT_ANCHOR = MESSAGE;
}

void fepor_poll_input(void) {
  if (fepor_ledger_on) fepor_ledger_poll();
  // the 2D queue of the last update has been handed over, see port_late_free.h
  fepor_late_free_drawn();
  poll_live_input();
  if (!INPUT_ENABLED) {
    return;
  }
  if (!PENDING_INPUT_ANCHOR.empty()) {
    log_milestone(PENDING_INPUT_ANCHOR.c_str());
    PENDING_INPUT_ANCHOR.clear();
  }
  if (fepor_sound_list_poll()) log_milestone("fepor: sound list done");
  if (fepor_events_finished()) log_milestone("fepor: event run finished");
  // random or bot input takes over from the script
  if (fepor_monkey_poll(FRAME)) return;
  while (NEXT_INPUT < INPUT_EVENTS.size()) {
    const InputEvent &EVENT = INPUT_EVENTS[NEXT_INPUT];
    if (!EVENT.UNTIL.empty() && INPUT_MILESTONES.count(EVENT.UNTIL)) {
      do {
        ++NEXT_INPUT;
      } while (NEXT_INPUT < INPUT_EVENTS.size() && INPUT_EVENTS[NEXT_INPUT].UNTIL == EVENT.UNTIL);
      set_test_buttons(0);
      continue;
    }
    unsigned int BASE = 0;
    if (!EVENT.MILESTONE.empty()) {
      const auto START = INPUT_MILESTONES.find(EVENT.MILESTONE);
      if (START == INPUT_MILESTONES.end()) break;
      BASE = START->second;
    }
    // a test controller reads its events at the next pump, so its buttons go out one frame early. the other steps
    // of the script keep their time
    const bool BUTTON_STEP = EVENT.CAPTURE.empty() && EVENT.FIXTURE.empty();
    if (FRAME + (BUTTON_STEP ? fepor_controls_test_lookahead() : 0u) - BASE < EVENT.FRAME) break;
    NEXT_INPUT++;
    if (!EVENT.CAPTURE.empty()) {
      INPUT_CAPTURES.push_back(EVENT.CAPTURE);
      continue;
    }
    if (!EVENT.FIXTURE.empty()) {
      if (EVENT.FIXTURE == "ts3-seed") {
        log_milestone(fepor_ts3_seed() ? "fepor: ts3 seed ready" : "fepor: ts3 seed failed");
        continue;
      }
      if (EVENT.FIXTURE == "sound-list") {
        log_milestone(fepor_sound_list_start() ? "fepor: sound list started" : "fepor: sound list failed");
        continue;
      }
      int CT1_OK = 0;
      if (fepor_controls_fixture(EVENT.FIXTURE.c_str(), &CT1_OK)) {
        log_milestone((std::string("fepor: ct1 fixture ") + EVENT.FIXTURE + (CT1_OK ? " ready" : " failed")).c_str());
        continue;
      }
      const bool READY = fepor_mr1_fixture(EVENT.FIXTURE.c_str());
      log_milestone((std::string("fepor: mr1 fixture ") + EVENT.FIXTURE + (READY ? " ready" : " failed")).c_str());
      continue;
    }
    set_test_buttons(EVENT.BUTTONS);
    std::printf("fepor: input frame %u buttons 0x%04x\n", FRAME, static_cast<unsigned int>(EVENT.BUTTONS));
  }
}

void fepor_symbol_name(const void *ADDRESS, char *TEXT, unsigned long LENGTH) {
  char NAME[512];
  if (fepor_symbol_lookup(ADDRESS, NAME, sizeof(NAME), nullptr)) {
    std::snprintf(TEXT, LENGTH, "%s", NAME);
    return;
  }
  std::snprintf(TEXT, LENGTH, "%p", ADDRESS);
}

extern "C" ProcWord GAME_OVER_SCRIPT[];

void fepor_log_process(const void *PROC, const void *SCRIPT, int STARTED) {
  if (STARTED && PHASE_CAPTURE && CAPTURE_DIR && SCRIPT == PHASE_BANNER_SCRIPT && lbl_8033A708.PHASE < 2 &&
      !PHASE_SEEN[lbl_8033A708.PHASE]) {
    PHASE_NUMBER = lbl_8033A708.PHASE;
    PHASE_SEEN[PHASE_NUMBER] = true;
    PHASE_START = FRAME;
  }
  if (STARTED && SCRIPT == FILE_MENU_SCRIPT && std::getenv("FEPOR_STATE_DUMP")) {
    log_milestone("fepor: file menu started");
  }
  if (!STARTED && PROC == BATTLE_PROC) {
    BATTLE_PROC = nullptr;
    log_milestone("fepor: battle end");
    log_battle_number("end");
  }
  if (STARTED && SCRIPT == GAME_OVER_SCRIPT) fepor_ledger_end("game over");
  if (!NAME_PROCESSES) return;
  const char *ACTION = STARTED ? "start" : "end";
  char NAME[512];
  unsigned long long OFFSET;
  if (fepor_symbol_lookup(SCRIPT, NAME, sizeof(NAME), &OFFSET)) {
    if (!OFFSET && !INPUT_PROC_ANCHORS.empty()) {
      const char *PREFIX = STARTED ? "fepor: proc started " : "fepor: proc ended ";
      const std::string MILESTONE = std::string(PREFIX) + NAME;
      if (INPUT_PROC_ANCHORS.count(MILESTONE)) log_milestone(MILESTONE.c_str());
    }
    if (OFFSET) {
      std::printf("fepor: proc %s frame %u %s+0x%llx (%p)\n", ACTION, FRAME, NAME, OFFSET, PROC);
    } else {
      std::printf("fepor: proc %s frame %u %s (%p)\n", ACTION, FRAME, NAME, PROC);
    }
    return;
  }
  std::printf("fepor: proc %s frame %u script %p (%p)\n", ACTION, FRAME, SCRIPT, PROC);
}

// the SDK reads zero bytes from a file that never opened and succeeds. a missing path leaves the cache entry's file info empty, and the
// native loader finishes such an entry as a load of zero bytes, where Aurora's worker would never complete the request
s32 fepor_dvd_read_prio(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, s32 PRIO) {
  if (LENGTH == 0 && INFO->length == 0) {
    return 0;
  }
  // a ticked run keeps the baton for the read, so no other game thread runs at a time the host's disc speed picks
  fepor_perf_disc_start(INFO, LENGTH);
  if (fepor_speed_enabled()) {
    const s32 RESULT = DVDReadPrio(INFO, ADDR, LENGTH, OFFSET, PRIO);
    fepor_perf_disc_end(INFO);
    fepor_disc_read_result(INFO, RESULT);
    return RESULT;
  }
  // the read waits for Aurora's disc worker, so the other game threads run meanwhile under the baton scheduler
  fepor_blocking_begin();
  const s32 RESULT = DVDReadPrio(INFO, ADDR, LENGTH, OFFSET, PRIO);
  fepor_perf_disc_end(INFO);
  fepor_disc_read_result(INFO, RESULT);
  fepor_blocking_end();
  return RESULT;
}

// each read ends in a callback of our own, which times it for a perf run and sees a failure. the loads are kept by info
static std::mutex READ_MUTEX;
static std::unordered_map<const DVDFileInfo *, DVDCallback> READS;

static void read_done(s32 RESULT, DVDFileInfo *INFO) {
  DVDCallback FINISHED = nullptr;
  {
    std::lock_guard<std::mutex> LOCK(READ_MUTEX);
    FINISHED = READS[INFO];
  }
  fepor_perf_disc_end(INFO);
  fepor_disc_read_result(INFO, RESULT);
  INFO->callback = FINISHED;
  if (FINISHED != nullptr) {
    FINISHED(RESULT, INFO);
  }
}

static BOOL read_async(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, DVDCallback FINISHED, s32 PRIO) {
  {
    std::lock_guard<std::mutex> LOCK(READ_MUTEX);
    READS[INFO] = FINISHED;
  }
  fepor_perf_disc_start(INFO, LENGTH);
  return DVDReadAsyncPrio(INFO, ADDR, LENGTH, OFFSET, read_done, PRIO);
}

// same for the cache's asynchronous load: the native driver completes the empty request and runs its callback
BOOL fepor_dvd_read_async_prio(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, DVDCallback FINISHED, s32 PRIO) {
  if (LENGTH == 0 && INFO->length == 0) {
    if (FINISHED != nullptr) {
      FINISHED(0, INFO);
    }
    return TRUE;
  }
  // a tick delivers the reads when the threads that wait for them stand still, which needs the baton. in parallel a thread that
  // polls for its read keeps the tick from ending, so there the read ends whenever aurora has it
  if (fepor_speed_enabled() && fepor_sched_baton()) {
    return fepor_disc_read_async(INFO, ADDR, LENGTH, OFFSET, FINISHED, PRIO);
  }
  return read_async(INFO, ADDR, LENGTH, OFFSET, FINISHED, PRIO);
}

// a failed open leaves the file info as the slot's last load left it, and the cache reuses its slots without clearing
// the info. the empty-file paths above need a zero length, or the read of a closed file fails and its completion never
// reaches the cache thread
BOOL fepor_dvd_open(const char *PATH, DVDFileInfo *INFO) {
  const BOOL RESULT = DVDOpen(PATH, INFO);
  if (!RESULT) {
    INFO->length = 0;
    INFO->startAddr = 0;
    INFO->auroraHandle = nullptr;
  }
  std::printf("fepor: DVD %s %s\n", RESULT ? "open" : "missing", PATH);
  return RESULT;
}

void fepor_capture_now(const char *NAME) { capture(NAME); }

void fepor_capture_milestone(const char *NAME, unsigned int DELAY_MS) {
  if (CAPTURE_DIR) {
    MILESTONES.push_back({NAME, game_ns() + static_cast<Uint64>(DELAY_MS) * SDL_NS_PER_MS});
  }
}

void fepor_title_started(void) {
  if (!TITLE_STARTED) {
    TITLE_STARTED = true;
    log_milestone("fepor: title screen reached");
    std::printf("fepor: title audio frame %llu\n", fepor_audio_dump_frames());
    fepor_capture_milestone("title", 2000);
  }
}

void fepor_new_game_started(void) {
  log_milestone("fepor: new game started");
  fepor_capture_milestone("new-game", 2000);
}

void fepor_chapter_ended(unsigned int CHAPTER) {
  char LINE[48];
  std::snprintf(LINE, sizeof(LINE), "fepor: chapter end %u", CHAPTER);
  log_milestone(LINE);
  fepor_ledger_end(LINE + 7);
}

void fepor_chapter_save_written(void) {
  log_milestone("fepor: chapter save written");
}

void fepor_chapter_save_selection(int CONFIRM) {
  log_milestone(CONFIRM ? "fepor: chapter save confirmation" : "fepor: chapter save slots");
}

void fepor_map_loaded(const char *NAME) {
  const std::string LINE = std::string("fepor: map loaded ") + NAME;
  log_milestone(LINE.c_str());
  if (CAPTURE_DIR && CAPTURED_MAPS.emplace(NAME).second) {
    if (!MAP_CAPTURE_SCHEDULED) {
      MAP_CAPTURE_SCHEDULED = true;
      fepor_capture_milestone("map", 3000);
    } else {
      const std::string CAPTURE_NAME = std::string("map-") + NAME;
      fepor_capture_milestone(CAPTURE_NAME.c_str(), 3000);
    }
  }
}

void fepor_player_phase(unsigned int TURN) {
  char LINE[48];
  std::snprintf(LINE, sizeof(LINE), "fepor: player phase %u", TURN);
  log_milestone(LINE);
  LIVE_STATE_AT = FRAME + 40;
  if (TURN == 1) {
    fepor_capture_milestone("phase", 2000);
  } else if (TURN == 2) {
    fepor_capture_milestone("phase2", 2000);
  }
}

void fepor_battle_started(const Proc802B0BB8 *PROC, int ON_MAP) {
  BATTLE_PROC = PROC;
  // a battle on the map has its step in MapBattleOpen
  if (!ON_MAP) PORT_LEDGER("battle");
  log_milestone("fepor: battle start");
  ++BATTLES;
  log_battle_number("start");
  std::printf("fepor: battle presentation %s\n", ON_MAP ? "map" : "scene");
  if (!BATTLE_CAPTURE_SCHEDULED) {
    BATTLE_CAPTURE_SCHEDULED = true;
    fepor_capture_milestone("battle", 2000);
  }
}
