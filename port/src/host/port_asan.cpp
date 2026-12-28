// the sanitizer build's view of the game's heaps. they live in one block of main memory, so the sanitizer would
// see one large allocation. everything but the payload of a used block is poisoned here, which makes an access past a
// block, to a freed block or to a block header a report. the game often reads a block once more in the frame that frees it:
// draws queued before a window closed, vertex arrays the gpu still draws, a save buffer or a script that ends itself. free
// leaves the payload alone, so that works on both, and a block is poisoned two ticks after its free. FEPOR_ASAN_STRICT=1
// poisons at once and reports those too. the allocator's own units are built without the address
// sanitizer (port/CMakeLists.txt). a normal build has empty bodies
#include "m2c/m2c_prelude.h"
#include "game/system/arena_heaps.h"
#include "game/port_asan.h"
#include "game/port_runtime.h"

#ifdef FEPOR_SANITIZE
#include "game/port_clock.h"
#include "game/port_platform.h"

#include <execinfo.h>
#include <sanitizer/asan_interface.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <map>
#include <mutex>
#include <string>
#include <thread>

namespace {
// who freed the memory a report is about, by the address the block started at
struct Freed {
  size_t SIZE;
  unsigned long long TICK;
  // allocations made so far when it was freed, by the window thread and by every other thread
  unsigned long long OWN;
  unsigned long long OTHER;
  int DEPTH;
  void *STACK[12];
};

std::mutex FREED_MUTEX;
unsigned long long OWN_ALLOCS;
unsigned long long OTHER_ALLOCS;
// blocks taken from memory that was freed less than two ticks before
unsigned long long OWN_REUSE;
unsigned long long OTHER_REUSE;

// the first allocation of the run is the window thread's
bool window_thread() {
  static const std::thread::id WINDOW = std::this_thread::get_id();
  return std::this_thread::get_id() == WINDOW;
}

std::map<uintptr_t, Freed> &freed_blocks() {
  static auto *BLOCKS = new std::map<uintptr_t, Freed>;
  return *BLOCKS;
}

void print_frames(void *const *STACK, int DEPTH) {
  for (int i = 0; i < DEPTH; ++i) {
    char NAME[256];
    unsigned long long OFFSET;
    if (fepor_symbol_lookup(STACK[i], NAME, sizeof(NAME), &OFFSET)) std::fprintf(stderr, " %s", NAME);
  }
  std::fputc('\n', stderr);
}

// runs after each report
void report_freed(const char *) {
  const uintptr_t AT = reinterpret_cast<uintptr_t>(__asan_get_report_address());
  const std::lock_guard<std::mutex> LOCK(FREED_MUTEX);
  auto &BLOCKS = freed_blocks();
  auto IT = BLOCKS.upper_bound(AT);
  if (IT == BLOCKS.begin()) return;
  --IT;
  if (AT - IT->first >= IT->second.SIZE) return;
  std::fprintf(stderr, "fepor: fz1 since that free %llu allocations by the window thread and %llu by others\n",
               OWN_ALLOCS - IT->second.OWN, OTHER_ALLOCS - IT->second.OTHER);
  std::fprintf(stderr, "fepor: fz1 at tick %llu, byte %zu of a block of %zu freed at tick %llu by", fepor_tick_count(),
               static_cast<size_t>(AT - IT->first), IT->second.SIZE, IT->second.TICK);
  print_frames(IT->second.STACK, IT->second.DEPTH);
}

// freed ranges that are not poisoned yet, start to end and tick
struct Late {
  uintptr_t END;
  unsigned long long TICK;
};
std::map<uintptr_t, Late> &late_ranges() {
  static auto *RANGES = new std::map<uintptr_t, Late>;
  return *RANGES;
}

bool strict() {
  static const bool ON = [] {
    const char *VALUE = std::getenv("FEPOR_ASAN_STRICT");
    return VALUE && VALUE[0] == '1';
  }();
  return ON;
}

// the caller holds the lock. what a new block takes is no longer waiting
bool take_range(uintptr_t FROM, uintptr_t TO) {
  auto &RANGES = late_ranges();
  bool TAKEN = false;
  auto IT = RANGES.lower_bound(FROM);
  if (IT != RANGES.begin() && std::prev(IT)->second.END > FROM) --IT;
  while (IT != RANGES.end() && IT->first < TO) {
    const uintptr_t START = IT->first;
    const Late OLD = IT->second;
    TAKEN |= fepor_tick_count() - OLD.TICK < 2;
    IT = RANGES.erase(IT);
    if (START < FROM) RANGES[START] = {FROM, OLD.TICK};
    if (OLD.END > TO) IT = RANGES.emplace(TO, OLD).first;
  }
  return TAKEN;
}

// the caller holds the lock
void poison_old() {
  auto &RANGES = late_ranges();
  const unsigned long long NOW = fepor_tick_count();
  for (auto IT = RANGES.begin(); IT != RANGES.end();) {
    if (NOW - IT->second.TICK < 2) {
      ++IT;
      continue;
    }
    __asan_poison_memory_region(reinterpret_cast<void *>(IT->first), IT->second.END - IT->first);
    IT = RANGES.erase(IT);
  }
}

struct Summary {
  ~Summary() {
    std::printf("fepor: fz1 heap allocations %llu window %llu other, from memory freed within two ticks %llu window %llu other\n",
                OWN_ALLOCS, OTHER_ALLOCS, OWN_REUSE, OTHER_REUSE);
  }
} SUMMARY;

const bool REPORT_HOOK = [] {
  __asan_set_error_report_callback(report_freed);
  return true;
}();

// who took each block, only for FEPOR_TEST_LEFTOVERS (port_monkey.cpp)
struct Owner {
  int DEPTH;
  void *STACK[12];
};

bool keeps_owners() {
  static const char *const VALUE = std::getenv("FEPOR_TEST_LEFTOVERS");
  return VALUE && VALUE[0] == '1';
}

std::map<uintptr_t, Owner> &owners() {
  static auto *BLOCKS = new std::map<uintptr_t, Owner>;
  return *BLOCKS;
}

// a block taken from the end of its heap keeps its size negated
u32 block_size(const Blk8032AB88 *BLOCK) {
  return static_cast<s32>(BLOCK->size) < 0 ? 0u - BLOCK->size : BLOCK->size;
}
}

void fepor_heap_created(const Heap8032AB88 *HEAP) {
  // the heap record itself stays readable
  __asan_poison_memory_region(reinterpret_cast<const u8 *>(HEAP) + HEAP8032AB88_HEADER,
                              static_cast<size_t>(HEAP->size) - HEAP8032AB88_HEADER);
}

void fepor_heap_destroyed(const Heap8032AB88 *HEAP) {
  const uintptr_t FROM = reinterpret_cast<uintptr_t>(HEAP);
  const std::lock_guard<std::mutex> LOCK(FREED_MUTEX);
  take_range(FROM, FROM + static_cast<size_t>(HEAP->size));
  __asan_unpoison_memory_region(HEAP, static_cast<size_t>(HEAP->size));
}

void fepor_asan_block_used(const Blk8032AB88 *BLOCK) {
  const uintptr_t FROM = reinterpret_cast<uintptr_t>(BLOCK);
  {
    const std::lock_guard<std::mutex> LOCK(FREED_MUTEX);
    auto &BLOCKS = freed_blocks();
    auto IT = BLOCKS.lower_bound(FROM);
    if (IT != BLOCKS.begin() && std::prev(IT)->first + std::prev(IT)->second.SIZE > FROM) --IT;
    while (IT != BLOCKS.end() && IT->first < FROM + block_size(BLOCK)) IT = BLOCKS.erase(IT);
    const bool TAKEN = take_range(FROM, FROM + block_size(BLOCK));
    if (keeps_owners()) {
      Owner &OWNER = owners()[FROM];
      OWNER.DEPTH = backtrace(OWNER.STACK, 12);
    }
    if (window_thread()) {
      ++OWN_ALLOCS;
      if (TAKEN) ++OWN_REUSE;
    } else {
      ++OTHER_ALLOCS;
      if (TAKEN && ++OTHER_REUSE <= 5) {
        void *STACK[12];
        std::fprintf(stderr, "fepor: fz1 other thread took fresh free memory by");
        print_frames(STACK, backtrace(STACK, 12));
      }
    }
  }
  __asan_poison_memory_region(BLOCK, BLK8032AB88_HEADER);
  __asan_unpoison_memory_region(reinterpret_cast<const u8 *>(BLOCK) + BLK8032AB88_HEADER,
                                block_size(BLOCK) - BLK8032AB88_HEADER);
}

// prints how many blocks of a heap each caller has now, for the callers whose number is not the one of the last call with this name
__attribute__((no_sanitize("address"))) void fepor_asan_print_owners(const Heap8032AB88 *HEAP, const char *PLACE) {
  static auto *BEFORE = new std::map<std::string, std::map<std::string, int>>;
  std::map<std::string, int> NOW;
  {
    const std::lock_guard<std::mutex> LOCK(FREED_MUTEX);
    for (const Blk8032AB88 *BLOCK = HEAP->used; BLOCK; BLOCK = BLOCK->next) {
      std::string NAMES = std::to_string(block_size(BLOCK));
      const auto IT = owners().find(reinterpret_cast<uintptr_t>(BLOCK));
      for (int i = 3; IT != owners().end() && i < IT->second.DEPTH; ++i) {
        char NAME[256];
        unsigned long long OFFSET;
        if (fepor_symbol_lookup(IT->second.STACK[i], NAME, sizeof(NAME), &OFFSET)) NAMES += std::string(" ") + NAME;
      }
      NOW[NAMES]++;
    }
  }
  const std::string KEY = std::string(PLACE) + HEAP->name;
  if (const auto OLD = BEFORE->find(KEY); OLD != BEFORE->end()) {
    for (const auto &[NAMES, COUNT] : NOW) {
      if (COUNT != OLD->second[NAMES]) std::printf("fepor: alive block %+d %s\n", COUNT - OLD->second[NAMES], NAMES.c_str());
    }
  }
  BEFORE->insert_or_assign(KEY, std::move(NOW));
}

void fepor_asan_block_freed(const Blk8032AB88 *BLOCK) {
  const uintptr_t FROM = reinterpret_cast<uintptr_t>(BLOCK);
  const std::lock_guard<std::mutex> LOCK(FREED_MUTEX);
  if (freed_blocks().count(FROM) || __asan_address_is_poisoned(reinterpret_cast<const u8 *>(BLOCK) + BLK8032AB88_HEADER)) {
    void *STACK[12];
    std::fprintf(stderr, "fepor: fz1 free of memory that is not in use by");
    print_frames(STACK, backtrace(STACK, 12));
    return;
  }
  Freed ENTRY{block_size(BLOCK), fepor_tick_count(), OWN_ALLOCS, OTHER_ALLOCS, 0, {}};
  ENTRY.DEPTH = backtrace(ENTRY.STACK, 12);
  freed_blocks()[FROM] = ENTRY;
  if (strict()) {
    __asan_poison_memory_region(BLOCK, ENTRY.SIZE);
    return;
  }
  poison_old();
  late_ranges()[FROM] = {FROM + ENTRY.SIZE, ENTRY.TICK};
}
#else
void fepor_heap_created(const Heap8032AB88 *) {}
void fepor_heap_destroyed(const Heap8032AB88 *) {}
void fepor_asan_block_used(const Blk8032AB88 *) {}
void fepor_asan_block_freed(const Blk8032AB88 *) {}
void fepor_asan_print_owners(const Heap8032AB88 *, const char *) {}
#endif
