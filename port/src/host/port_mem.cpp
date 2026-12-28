// see include/game/port_mem.h
#include "game/port_mem.h"
#include "game/port_clock.h"
#include "game/port_disc_direct.h"
#include "game/port_platform.h"
#include "game/port_texobj.h"

#include <aurora/gfx.h>

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define PSAPI_VERSION 2
#include <windows.h>
#include <psapi.h>
#else
#include <dirent.h>
#include <malloc.h>
#include <time.h>
#include <unistd.h>
#endif

// aurora's counters of its texture caches (lib/gx/texture.hpp), which its public headers leave out. those of a frame start again at
// its end, the sizes stay
namespace aurora::gx {
struct TextureStats {
  uint64_t uploadBytes;
  uint64_t hashedBytes;
  uint64_t objectHits;
  uint64_t contentHits;
  uint64_t replacementHits;
  uint64_t misses;
  uint64_t evictions;
  uint64_t contentCacheBytes;
  uint64_t contentCacheEntries;
  uint64_t copyCacheBytes;
  uint64_t copyCacheEntries;
  uint64_t copyCacheHits;
  uint64_t copyCacheMisses;
  uint64_t copyCacheEvictions;
  uint64_t currentCopyBytes;
  uint64_t pendingLoads;
  uint64_t publishes;
  uint64_t publishBytes;
};
const TextureStats &texture_stats() noexcept;
namespace fifo {
void drain();
}
} // namespace aurora::gx

extern "C" {
int fepor_mem_on = 0;
}

namespace {

struct Memory {
  // in KiB. on windows what the process has committed for itself and what of it is in memory
  uint64_t PRIVATE = 0;
  uint64_t RESIDENT = 0;
  // in the c heap, and what the heap keeps of what was freed. 0 on windows
  uint64_t HEAP = 0;
  uint64_t HEAP_FREE = 0;
};

FILE *ROWS;
FILE *STEPS;
FILE *TIMES;
std::mutex MUTEX;
unsigned int EVERY = 600;
unsigned int FRAME;
double LAST_MS;
double LAST_CPU;
// the steps of the start but aurora_initialize
double START_CPU;
struct Sums {
  uint64_t HASHED, OBJECT_HITS, CONTENT_HITS, MISSES, UPLOADED;
} SUMS;

#ifdef _WIN32
uint64_t file_time(const FILETIME &T) { return uint64_t(T.dwHighDateTime) << 32 | T.dwLowDateTime; }

double process_ms() {
  FILETIME CREATED, EXITED, KERNEL, USER, NOW;
  GetProcessTimes(GetCurrentProcess(), &CREATED, &EXITED, &KERNEL, &USER);
  GetSystemTimePreciseAsFileTime(&NOW);
  return double(file_time(NOW) - file_time(CREATED)) / 1.0e4;
}

double window_ms() {
  FILETIME CREATED, EXITED, KERNEL, USER;
  GetThreadTimes(GetCurrentThread(), &CREATED, &EXITED, &KERNEL, &USER);
  return double(file_time(KERNEL) + file_time(USER)) / 1.0e4;
}

double cpu_ms() {
  FILETIME CREATED, EXITED, KERNEL, USER;
  GetProcessTimes(GetCurrentProcess(), &CREATED, &EXITED, &KERNEL, &USER);
  return double(file_time(KERNEL) + file_time(USER)) / 1.0e4;
}

Memory memory() {
  Memory RESULT;
  PROCESS_MEMORY_COUNTERS_EX COUNTERS{};
  if (GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&COUNTERS), sizeof(COUNTERS))) {
    RESULT.PRIVATE = COUNTERS.PrivateUsage / 1024;
    RESULT.RESIDENT = COUNTERS.WorkingSetSize / 1024;
  }
  return RESULT;
}

std::string threads() { return {}; }
#else
double clock_ms(clockid_t CLOCK) {
  timespec T{};
  clock_gettime(CLOCK, &T);
  return double(T.tv_sec) * 1.0e3 + double(T.tv_nsec) / 1.0e6;
}

double process_ms() {
  // field 22 of stat is the start in clock ticks since boot, after the name in brackets
  static const double START = [] {
    char TEXT[1024] = {};
    FILE *IN = std::fopen("/proc/self/stat", "r");
    if (!IN) return clock_ms(CLOCK_BOOTTIME);
    const size_t GOT = std::fread(TEXT, 1, sizeof(TEXT) - 1, IN);
    std::fclose(IN);
    const char *AT = GOT ? std::strrchr(TEXT, ')') : nullptr;
    for (int i = 0; AT && i < 20; i++) AT = std::strchr(AT + 1, ' ');
    return AT ? std::atof(AT) * 1.0e3 / double(sysconf(_SC_CLK_TCK)) : clock_ms(CLOCK_BOOTTIME);
  }();
  return clock_ms(CLOCK_BOOTTIME) - START;
}

double cpu_ms() { return clock_ms(CLOCK_PROCESS_CPUTIME_ID); }
double window_ms() { return clock_ms(CLOCK_THREAD_CPUTIME_ID); }

Memory memory() {
  Memory RESULT;
  if (FILE *IN = std::fopen("/proc/self/smaps_rollup", "r")) {
    char LINE[256];
    unsigned long long KIB;
    while (std::fgets(LINE, sizeof(LINE), IN)) {
      if (std::sscanf(LINE, "Rss: %llu", &KIB) == 1) RESULT.RESIDENT = KIB;
      if (std::sscanf(LINE, "Anonymous: %llu", &KIB) == 1) RESULT.PRIVATE = KIB;
    }
    std::fclose(IN);
  }
  const struct mallinfo2 INFO = mallinfo2();
  RESULT.HEAP = (INFO.uordblks + INFO.hblkhd) / 1024;
  RESULT.HEAP_FREE = INFO.fordblks / 1024;
  return RESULT;
}

// the cpu time of every thread by its name, in ms
std::string threads() {
  std::string RESULT;
  DIR *TASKS = opendir("/proc/self/task");
  if (!TASKS) return RESULT;
  while (const dirent *ENTRY = readdir(TASKS)) {
    if (ENTRY->d_name[0] == '.') continue;
    const std::string AT = std::string("/proc/self/task/") + ENTRY->d_name;
    char NAME[64] = "?";
    unsigned long long RUN_NS = 0;
    if (FILE *IN = std::fopen((AT + "/comm").c_str(), "r")) {
      if (std::fgets(NAME, sizeof(NAME), IN)) NAME[std::strcspn(NAME, "\n")] = 0;
      std::fclose(IN);
    }
    if (FILE *IN = std::fopen((AT + "/schedstat").c_str(), "r")) {
      if (std::fscanf(IN, "%llu", &RUN_NS) != 1) RUN_NS = 0;
      std::fclose(IN);
    }
    char TEXT[128];
    std::snprintf(TEXT, sizeof(TEXT), "%s%s/%s=%.0f", RESULT.empty() ? "" : ";", NAME, ENTRY->d_name, double(RUN_NS) / 1.0e6);
    RESULT += TEXT;
  }
  closedir(TASKS);
  return RESULT;
}
#endif

} // namespace

extern "C" {

void fepor_mem_init(void) {
  const char *PREFIX = std::getenv("FEPOR_MEM_OUT");
  if (!PREFIX || !*PREFIX) return;
  if (const char *VALUE = std::getenv("FEPOR_MEM_EVERY"); VALUE && std::atoi(VALUE) > 0) EVERY = unsigned(std::atoi(VALUE));
  STEPS = std::fopen((std::string(PREFIX) + "start.tsv").c_str(), "wb");
  ROWS = std::fopen((std::string(PREFIX) + "mem.tsv").c_str(), "wb");
  TIMES = std::fopen((std::string(PREFIX) + "frames.tsv").c_str(), "wb");
  if (!STEPS || !ROWS || !TIMES) return;
  std::fputs("frame\ttick\tms\tcpu_ms\twindow_ms\n", TIMES);
  std::fputs("step\tat_ms\ttook_ms\tcpu_ms\n", STEPS);
  std::fputs("ms\ttick\tframe\tprivate_kb\tresident_kb\theap_kb\theap_free_kb\tcpu_ms\thashed_kb\tobject_hits\tcontent_hits\tmisses\t"
             "uploaded_kb\tcontent_cache_kb\tcontent_cache_n\tcopy_cache_kb\tcopy_cache_n\tcopy_held_kb\tcopies_kept\tcopies_most\t"
             "copies_dropped\tcopies_stale\tcopies_late\ttex_asked\ttex_same\ttex_changed\ttex_kb\ttex_same_kb\tdisc_reads\tdisc_kb\tdisc_image_kb\tdisc_cache_kb\tsymbols\tpipelines\tthreads\twhat\n", ROWS);
  fepor_mem_on = 1;
  fepor_mem_step("process start to main");
}

void fepor_mem_step(const char *NAME) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  const double NOW = process_ms(), CPU = cpu_ms();
  std::fprintf(STEPS, "%s\t%.1f\t%.1f\t%.1f\n", NAME, NOW, NOW - LAST_MS, CPU - LAST_CPU);
  std::fflush(STEPS);
  if (std::strcmp(NAME, "aurora_initialize") != 0) START_CPU += CPU - LAST_CPU;
  LAST_MS = NOW;
  LAST_CPU = CPU;
}

void fepor_mem_row(const char *WHAT) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  const Memory M = memory();
  const aurora::gx::TextureStats &T = aurora::gx::texture_stats();
  FeporTexObjStats O;
  fepor_texobj_stats(&O);
  FeporDiscDirectStats D;
  fepor_disc_direct_stats(&D);
  FeporCopyTexStats C;
  fepor_copy_tex_stats(&C);
  std::fprintf(ROWS, "%.1f\t%llu\t%u", process_ms(), fepor_tick_count(), FRAME);
  for (const uint64_t VALUE : {M.PRIVATE, M.RESIDENT, M.HEAP, M.HEAP_FREE}) std::fprintf(ROWS, "\t%llu", static_cast<unsigned long long>(VALUE));
  std::fprintf(ROWS, "\t%.1f", cpu_ms());
  for (const uint64_t VALUE : {SUMS.HASHED / 1024, SUMS.OBJECT_HITS, SUMS.CONTENT_HITS, SUMS.MISSES, SUMS.UPLOADED / 1024, T.contentCacheBytes / 1024,
                               T.contentCacheEntries, T.copyCacheBytes / 1024, T.copyCacheEntries, T.currentCopyBytes / 1024}) {
    std::fprintf(ROWS, "\t%llu", static_cast<unsigned long long>(VALUE));
  }
  std::fprintf(ROWS, "\t%u\t%u\t%u\t%u\t%u", C.KEPT, C.MOST, C.DROPPED, C.STALE, C.LATE);
  for (const unsigned long long VALUE : {O.ASKED, O.SAME, O.CHANGED, O.ASKED_BYTES / 1024, O.SAME_BYTES / 1024, D.READS, D.BYTES / 1024,
                                         D.FROM_IMAGE / 1024, (unsigned long long)D.CACHE_BYTES / 1024, (unsigned long long)fepor_symbol_lookups()}) {
    std::fprintf(ROWS, "\t%llu", VALUE);
  }
  std::fprintf(ROWS, "\t%u\t%s\t%s\n", aurora_get_stats()->createdPipelines,
               threads().c_str(), WHAT);
  std::fflush(ROWS);
}

unsigned long long fepor_mem_private_kb(void) { return fepor_mem_on ? memory().PRIVATE : 0; }

unsigned int fepor_mem_start_ms(void) { return static_cast<unsigned int>(START_CPU); }

void fepor_mem_frame_end(void) {
  if (!fepor_mem_on) return;
  // the counts of the frame are aurora's fifo thread's until it is done, and start again when the frame ends
  aurora::gx::fifo::drain();
  const aurora::gx::TextureStats &T = aurora::gx::texture_stats();
  SUMS.HASHED += T.hashedBytes;
  SUMS.OBJECT_HITS += T.objectHits;
  SUMS.CONTENT_HITS += T.contentHits;
  SUMS.MISSES += T.misses;
  SUMS.UPLOADED += T.uploadBytes;
}

void fepor_mem_frame_done(unsigned int NUMBER) {
  if (!fepor_mem_on) return;
  FRAME = NUMBER;
  // the time since the last frame's end, all threads and the window thread
  static double LAST[3];
  const double NOW[3] = {process_ms(), cpu_ms(), window_ms()};
  std::fprintf(TIMES, "%u\t%llu\t%.2f\t%.2f\t%.2f\n", FRAME, fepor_tick_count(), NOW[0] - LAST[0], NOW[1] - LAST[1], NOW[2] - LAST[2]);
  std::memcpy(LAST, NOW, sizeof(LAST));
  if (FRAME == 1) fepor_mem_step("first frame of the game");
  if (FRAME % EVERY == 0) fepor_mem_row("");
}

}
