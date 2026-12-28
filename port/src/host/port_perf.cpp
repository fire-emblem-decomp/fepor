// frame time split and sampling profiler, off unless FEPOR_PERF_OUT is set. see port_perf.h
#include "game/port_perf.h"

extern "C" int fepor_perf_on = 0;

#ifndef _WIN32

extern "C" {
void fepor_perf_init(void) {}
void fepor_perf_phase_set(int) {}
void fepor_perf_frame_end(unsigned int) {}
void fepor_perf_mark_set(const char *) {}
void fepor_perf_disc_start(const void *, long) {}
void fepor_perf_disc_end(const void *) {}
void fepor_perf_shutdown_write(void) {}
}

#else

#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <dolphin/gx.h>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <intrin.h>
#include <tlhelp32.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace {

constexpr int DEPTH = 48;
const char *const PHASE_NAMES[FEPOR_PERF_PHASES] = {"game", "begin", "end", "ui", "host", "sleep", "disc", "turns", "pump"};

std::string PREFIX;
uint64_t QPC_HZ;
uint64_t QPC_START;
std::atomic<int> PHASE{FEPOR_PERF_GAME};
std::atomic<int> MARK{0};
std::atomic<unsigned int> FRAME_NUMBER{0};
uint64_t PHASE_SINCE;
uint64_t PHASE_NS[FEPOR_PERF_PHASES];
// the window thread's cycles per phase, exact where the sampler's attribution is not
uint64_t PHASE_CYCLES[FEPOR_PERF_PHASES];
ULONG64 PHASE_CYCLES_SINCE;
HANDLE WINDOW_HANDLE;
uint64_t LAST_FRAME_NS;
uint64_t LAST_WINDOW_CYCLES;
uint64_t LAST_PROCESS_CYCLES;
u32 LAST_TEXOBJ;
FILE *FRAMES_FILE;
std::mutex LOG_MUTEX;
std::vector<std::pair<uint64_t, std::string>> MARKS;
struct Read {
  uint64_t START;
  uint64_t END;
  long LENGTH;
};
std::vector<Read> READS;
std::unordered_map<const void *, size_t> OPEN_READS;

struct Key {
  DWORD TID;
  int MARK;
  int PHASE;
  std::vector<uint64_t> STACK;
  bool operator<(const Key &O) const {
    if (TID != O.TID) return TID < O.TID;
    if (MARK != O.MARK) return MARK < O.MARK;
    if (PHASE != O.PHASE) return PHASE < O.PHASE;
    return STACK < O.STACK;
  }
};
struct Total {
  uint64_t SAMPLES = 0;
  uint64_t CYCLES = 0;
};
std::map<Key, Total> SAMPLES;
struct Thread {
  HANDLE HANDLE_VALUE = nullptr;
  std::string NAME;
  uint64_t CYCLES = 0;
  uint64_t CPU_100NS = 0;
  std::vector<uint64_t> STACK;
};
std::map<DWORD, Thread> THREADS;
std::thread SAMPLER;
std::atomic<bool> STOP{false};
unsigned int INTERVAL_US;
uint64_t TSC_START;

uint64_t now_ns() {
  LARGE_INTEGER NOW;
  QueryPerformanceCounter(&NOW);
  const uint64_t D = uint64_t(NOW.QuadPart) - QPC_START;
  return D / QPC_HZ * 1000000000ull + D % QPC_HZ * 1000000000ull / QPC_HZ;
}

std::string thread_name(HANDLE THREAD) {
  PWSTR WIDE = nullptr;
  std::string DEST;
  if (SUCCEEDED(GetThreadDescription(THREAD, &WIDE)) && WIDE) {
    for (const wchar_t *P = WIDE; *P; ++P) DEST += char(*P < 128 ? *P : '?');
    LocalFree(WIDE);
  }
  return DEST;
}

uint64_t cpu_100ns(HANDLE THREAD) {
  FILETIME CREATED, EXITED, KERNEL, USER;
  if (!GetThreadTimes(THREAD, &CREATED, &EXITED, &KERNEL, &USER)) return 0;
  return (uint64_t(KERNEL.dwHighDateTime) << 32 | KERNEL.dwLowDateTime) +
         (uint64_t(USER.dwHighDateTime) << 32 | USER.dwLowDateTime);
}

void refresh_threads() {
  HANDLE SNAPSHOT = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (SNAPSHOT == INVALID_HANDLE_VALUE) return;
  THREADENTRY32 ENTRY{};
  ENTRY.dwSize = sizeof(ENTRY);
  for (BOOL MORE = Thread32First(SNAPSHOT, &ENTRY); MORE; MORE = Thread32Next(SNAPSHOT, &ENTRY)) {
    if (ENTRY.th32OwnerProcessID != GetCurrentProcessId() || ENTRY.th32ThreadID == GetCurrentThreadId()) continue;
    Thread &T = THREADS[ENTRY.th32ThreadID];
    if (!T.HANDLE_VALUE) {
      T.HANDLE_VALUE = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE,
                                  ENTRY.th32ThreadID);
    }
    if (T.HANDLE_VALUE && T.NAME.empty()) T.NAME = thread_name(T.HANDLE_VALUE);
  }
  CloseHandle(SNAPSHOT);
}

// the target is suspended: nothing here may allocate, print or take a lock the target could hold
int capture_stack(HANDLE THREAD, uint64_t *DEST) {
  if (SuspendThread(THREAD) == DWORD(-1)) return 0;
  alignas(16) CONTEXT C;
  C.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
  int COUNT = 0;
  if (GetThreadContext(THREAD, &C)) {
    __try {
      while (C.Rip && COUNT < DEPTH) {
        DEST[COUNT++] = C.Rip;
        DWORD64 BASE = 0;
        PRUNTIME_FUNCTION FUNCTION = RtlLookupFunctionEntry(C.Rip, &BASE, nullptr);
        if (FUNCTION) {
          void *DATA = nullptr;
          DWORD64 FRAME = 0;
          RtlVirtualUnwind(UNW_FLAG_NHANDLER, BASE, C.Rip, FUNCTION, &C, &DATA, &FRAME, nullptr);
        } else {
          C.Rip = *reinterpret_cast<const DWORD64 *>(C.Rsp);
          C.Rsp += 8;
        }
      }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
  }
  ResumeThread(THREAD);
  return COUNT;
}

void sample_loop() {
  SetThreadDescription(GetCurrentThread(), L"fepor perf sampler");
  HANDLE TIMER = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
  uint64_t STACK[DEPTH];
  unsigned int ROUND = 0;
  while (!STOP.load()) {
    LARGE_INTEGER DUE;
    DUE.QuadPart = -int64_t(INTERVAL_US) * 10;
    if (TIMER && SetWaitableTimer(TIMER, &DUE, 0, nullptr, nullptr, FALSE)) {
      WaitForSingleObject(TIMER, 100);
    } else {
      Sleep(1);
    }
    if (ROUND++ % 100 == 0) refresh_threads();
    const int NOW_PHASE = PHASE.load(std::memory_order_relaxed);
    const int NOW_MARK = MARK.load(std::memory_order_relaxed);
    for (auto &ENTRY : THREADS) {
      Thread &T = ENTRY.second;
      if (!T.HANDLE_VALUE) continue;
      ULONG64 CYCLES = 0;
      if (!QueryThreadCycleTime(T.HANDLE_VALUE, &CYCLES)) continue;
      const uint64_t USED = CYCLES - T.CYCLES;
      T.CYCLES = CYCLES;
      T.CPU_100NS = cpu_100ns(T.HANDLE_VALUE);
      // a thread that used no cycles has not moved since its last stack
      if (USED || T.STACK.empty()) {
        const int COUNT = capture_stack(T.HANDLE_VALUE, STACK);
        T.STACK.assign(STACK, STACK + COUNT);
      }
      Total &SUM = SAMPLES[Key{ENTRY.first, NOW_MARK, NOW_PHASE, T.STACK}];
      SUM.SAMPLES++;
      SUM.CYCLES += USED;
    }
  }
  if (TIMER) CloseHandle(TIMER);
}

std::string symbol_of(HANDLE PROCESS, uint64_t PC) {
  alignas(SYMBOL_INFO) unsigned char STORAGE[sizeof(SYMBOL_INFO) + 512] = {};
  SYMBOL_INFO *SYMBOL = reinterpret_cast<SYMBOL_INFO *>(STORAGE);
  SYMBOL->SizeOfStruct = sizeof(*SYMBOL);
  SYMBOL->MaxNameLen = 511;
  DWORD64 OFFSET = 0;
  IMAGEHLP_MODULE64 MODULE{};
  MODULE.SizeOfStruct = sizeof(MODULE);
  const bool HAS_MODULE = SymGetModuleInfo64(PROCESS, PC, &MODULE);
  std::string DEST = HAS_MODULE ? MODULE.ModuleName : "?";
  DEST += '!';
  if (SymFromAddr(PROCESS, PC, &OFFSET, SYMBOL)) {
    DEST += SYMBOL->Name;
  } else {
    char TEXT[24];
    std::snprintf(TEXT, sizeof(TEXT), "0x%llx", static_cast<unsigned long long>(PC));
    DEST += TEXT;
  }
  return DEST;
}

void write_samples() {
  HANDLE PROCESS = GetCurrentProcess();
  HANDLE SYMBOLS = nullptr;
  if (!DuplicateHandle(PROCESS, PROCESS, PROCESS, &SYMBOLS, 0, FALSE, DUPLICATE_SAME_ACCESS)) return;
  SymSetOptions(SYMOPT_DEFERRED_LOADS | SYMOPT_UNDNAME);
  if (!SymInitialize(SYMBOLS, nullptr, TRUE)) {
    CloseHandle(SYMBOLS);
    return;
  }
  FILE *DEST = std::fopen((PREFIX + "samples.tsv").c_str(), "wb");
  if (DEST) {
    std::unordered_map<uint64_t, std::string> NAMES;
    std::fputs("tid\tthread\tmark\tphase\tsamples\tcycles\tstack\n", DEST);
    for (const auto &ENTRY : SAMPLES) {
      const Key &K = ENTRY.first;
      std::fprintf(DEST, "%lu\t%s\t%d\t%s\t%llu\t%llu\t", K.TID, THREADS[K.TID].NAME.c_str(), K.MARK, PHASE_NAMES[K.PHASE],
                   static_cast<unsigned long long>(ENTRY.second.SAMPLES), static_cast<unsigned long long>(ENTRY.second.CYCLES));
      for (size_t I = 0; I < K.STACK.size(); ++I) {
        // a return address belongs to the call before it
        const uint64_t PC = K.STACK[I] - (I ? 1 : 0);
        auto FOUND = NAMES.find(PC);
        if (FOUND == NAMES.end()) FOUND = NAMES.emplace(PC, symbol_of(SYMBOLS, PC)).first;
        std::fprintf(DEST, "%s%s", I ? ";" : "", FOUND->second.c_str());
      }
      std::fputc('\n', DEST);
    }
    std::fclose(DEST);
  }
  SymCleanup(SYMBOLS);
  CloseHandle(SYMBOLS);
}

} // namespace

extern "C" {

void fepor_perf_init(void) {
  const char *VALUE = std::getenv("FEPOR_PERF_OUT");
  if (!VALUE || !*VALUE) return;
  PREFIX = VALUE;
  LARGE_INTEGER NUMBER;
  QueryPerformanceFrequency(&NUMBER);
  QPC_HZ = uint64_t(NUMBER.QuadPart);
  QueryPerformanceCounter(&NUMBER);
  QPC_START = uint64_t(NUMBER.QuadPart);
  TSC_START = __rdtsc();
  FRAMES_FILE = std::fopen((PREFIX + "frames.tsv").c_str(), "wb");
  if (!FRAMES_FILE) return;
  std::fputs("frame\tt_ns\tmark\tinterval_ns", FRAMES_FILE);
  for (const char *NAME : PHASE_NAMES) std::fprintf(FRAMES_FILE, "\t%s_ns", NAME);
  for (const char *NAME : PHASE_NAMES) std::fprintf(FRAMES_FILE, "\t%s_cyc", NAME);
  std::fputs("\ttexobjs\twindow_cycles\tprocess_cycles\tdraws\tpipelines\tupload_bytes\n", FRAMES_FILE);
  DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &WINDOW_HANDLE, 0, FALSE,
                  DUPLICATE_SAME_ACCESS);
  fepor_perf_on = 1;
  const char *SAMPLE = std::getenv("FEPOR_PERF_SAMPLE");
  if (SAMPLE && std::atoi(SAMPLE) > 0) {
    INTERVAL_US = unsigned(std::atoi(SAMPLE));
    SAMPLER = std::thread(sample_loop);
  }
}

void fepor_perf_phase_set(int NEXT) {
  const uint64_t NOW = now_ns();
  const int PREVIOUS = PHASE.load(std::memory_order_relaxed);
  PHASE_NS[PREVIOUS] += NOW - PHASE_SINCE;
  PHASE_SINCE = NOW;
  ULONG64 CYCLES = 0;
  QueryThreadCycleTime(GetCurrentThread(), &CYCLES);
  PHASE_CYCLES[PREVIOUS] += CYCLES - PHASE_CYCLES_SINCE;
  PHASE_CYCLES_SINCE = CYCLES;
  PHASE.store(NEXT, std::memory_order_relaxed);
}

void fepor_perf_frame_end(unsigned int FRAME) {
  if (!fepor_perf_on) return;
  fepor_perf_phase_set(PHASE.load(std::memory_order_relaxed));
  const uint64_t NOW = now_ns();
  ULONG64 WINDOW = 0;
  ULONG64 PROCESS = 0;
  QueryThreadCycleTime(WINDOW_HANDLE, &WINDOW);
  QueryProcessCycleTime(GetCurrentProcess(), &PROCESS);
  const AuroraStats *STATS = aurora_get_stats();
  std::fprintf(FRAMES_FILE, "%u\t%llu\t%d\t%llu", FRAME, static_cast<unsigned long long>(NOW), MARK.load(),
               static_cast<unsigned long long>(NOW - LAST_FRAME_NS));
  for (uint64_t &NS : PHASE_NS) {
    std::fprintf(FRAMES_FILE, "\t%llu", static_cast<unsigned long long>(NS));
    NS = 0;
  }
  for (uint64_t &CYCLES : PHASE_CYCLES) {
    std::fprintf(FRAMES_FILE, "\t%llu", static_cast<unsigned long long>(CYCLES));
    CYCLES = 0;
  }
  // aurora hands out texture object ids in order, so a new one counts the objects made since the last frame
  GXTexObj PROBE;
  static u8 PROBE_DATA[32];
  GXInitTexObj(&PROBE, PROBE_DATA, 4, 4, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
  u32 ID = 0;
  std::memcpy(&ID, reinterpret_cast<const u8 *>(&PROBE) + 48, sizeof(ID));
  std::fprintf(FRAMES_FILE, "\t%u", ID - LAST_TEXOBJ - 1);
  LAST_TEXOBJ = ID;
  std::fprintf(FRAMES_FILE, "\t%llu\t%llu\t%u\t%u\t%u\n", static_cast<unsigned long long>(WINDOW - LAST_WINDOW_CYCLES),
               static_cast<unsigned long long>(PROCESS - LAST_PROCESS_CYCLES), STATS->drawCallCount, STATS->createdPipelines,
               STATS->lastTextureUploadSize);
  LAST_FRAME_NS = NOW;
  LAST_WINDOW_CYCLES = WINDOW;
  LAST_PROCESS_CYCLES = PROCESS;
  FRAME_NUMBER = FRAME;
}

void fepor_perf_mark_set(const char *MESSAGE) {
  if (!fepor_perf_on) return;
  std::lock_guard<std::mutex> LOCK(LOG_MUTEX);
  MARKS.emplace_back(now_ns(), MESSAGE);
  MARK = int(MARKS.size());
}

void fepor_perf_disc_start(const void *INFO, long LENGTH) {
  if (!fepor_perf_on) return;
  std::lock_guard<std::mutex> LOCK(LOG_MUTEX);
  OPEN_READS[INFO] = READS.size();
  READS.push_back({now_ns(), 0, LENGTH});
}

void fepor_perf_disc_end(const void *INFO) {
  if (!fepor_perf_on) return;
  std::lock_guard<std::mutex> LOCK(LOG_MUTEX);
  const auto FOUND = OPEN_READS.find(INFO);
  if (FOUND == OPEN_READS.end()) return;
  READS[FOUND->second].END = now_ns();
  OPEN_READS.erase(FOUND);
}

void fepor_perf_shutdown_write(void) {
  if (!fepor_perf_on) return;
  if (SAMPLER.joinable()) {
    STOP = true;
    SAMPLER.join();
  }
  fepor_perf_on = 0;
  std::fclose(FRAMES_FILE);
  // how long a 1 ms sleep really takes in this process, which tells the timer resolution it got
  const uint64_t SLEEP_START = now_ns();
  for (int I = 0; I < 50; ++I) Sleep(1);
  const uint64_t SLEEP_NS = (now_ns() - SLEEP_START) / 50;
  const uint64_t NS = now_ns();
  const uint64_t TSC = __rdtsc() - TSC_START;
  FILE *DEST = std::fopen((PREFIX + "marks.tsv").c_str(), "wb");
  if (DEST) {
    std::fprintf(DEST, "mark\tt_ns\tmessage\n0\t0\tstart, tsc_hz %llu run_ns %llu sleep1_ns %llu\n",
                 static_cast<unsigned long long>(double(TSC) * 1.0e9 / double(NS)), static_cast<unsigned long long>(NS),
                 static_cast<unsigned long long>(SLEEP_NS));
    for (size_t I = 0; I < MARKS.size(); ++I) {
      std::fprintf(DEST, "%zu\t%llu\t%s\n", I + 1, static_cast<unsigned long long>(MARKS[I].first), MARKS[I].second.c_str());
    }
    std::fclose(DEST);
  }
  DEST = std::fopen((PREFIX + "disc.tsv").c_str(), "wb");
  if (DEST) {
    std::fputs("start_ns\tend_ns\tbytes\n", DEST);
    for (const Read &R : READS) {
      std::fprintf(DEST, "%llu\t%llu\t%ld\n", static_cast<unsigned long long>(R.START), static_cast<unsigned long long>(R.END),
                   R.LENGTH);
    }
    std::fclose(DEST);
  }
  refresh_threads();
  DEST = std::fopen((PREFIX + "threads.tsv").c_str(), "wb");
  if (DEST) {
    std::fputs("tid\tname\tcpu_ms\n", DEST);
    for (auto &ENTRY : THREADS) {
      Thread &T = ENTRY.second;
      const uint64_t CPU = T.HANDLE_VALUE ? cpu_100ns(T.HANDLE_VALUE) : 0;
      std::fprintf(DEST, "%lu\t%s\t%.1f\n", ENTRY.first, T.NAME.c_str(), double(CPU ? CPU : T.CPU_100NS) / 1.0e4);
    }
    std::fclose(DEST);
  }
  if (INTERVAL_US) write_samples();
}

}

#endif
