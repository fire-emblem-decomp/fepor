// see include/game/port_disc_direct.h
#include "game/port_disc_direct.h"
#include "game/port_disc_select.h"
#include "game/port_platform.h"
#include "game/port_runtime.h"

#include <SDL3/SDL_iostream.h>
#include <aurora/dvd.h>
#include <dolphin/dvd.h>
#include <nod.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <mutex>
#include <string>
#include <vector>

// aurora's own handle of the disc's data, which its headers leave out
namespace aurora::dvd::impl {
extern NodHandle *s_partition;
}

namespace {

// where a file lies in the image. the game's files never change, so an open file is one of these and a position
struct Extent {
  uint32_t START;
  uint32_t SIZE;
};

struct Open {
  Extent FILE;
  int64_t AT;
};

// files that belong together lie together, so a small read brings its neighbours along
constexpr uint32_t BLOCK = 256 * 1024;
constexpr size_t BLOCKS = 32;

struct Block {
  uint64_t START;
  uint32_t SIZE;
  std::vector<uint8_t> DATA;
};

std::mutex MUTEX;
SDL_IOStream *IMAGE;
// the last used first
std::list<Block> CACHE;
std::vector<Extent> EXTENTS;
FeporDiscDirectStats STATS;

uint32_t be32(const uint8_t *AT) { return uint32_t(AT[0]) << 24 | uint32_t(AT[1]) << 16 | uint32_t(AT[2]) << 8 | AT[3]; }

// the caller holds the lock. less than SIZE only at the image's end, -1 for an error
int64_t read_image(uint64_t AT, uint8_t *DEST, size_t SIZE) {
  if (!IMAGE || SDL_SeekIO(IMAGE, static_cast<Sint64>(AT), SDL_IO_SEEK_SET) < 0) return -1;
  size_t DONE = 0;
  while (DONE < SIZE) {
    const size_t GOT = SDL_ReadIO(IMAGE, DEST + DONE, SIZE - DONE);
    if (GOT == 0) {
      if (SDL_GetIOStatus(IMAGE) == SDL_IO_STATUS_ERROR) return -1;
      break;
    }
    DONE += GOT;
  }
  STATS.FROM_IMAGE += DONE;
  return static_cast<int64_t>(DONE);
}

const Block *block_at(uint64_t START) {
  const auto FOUND = std::find_if(CACHE.begin(), CACHE.end(), [START](const Block &B) { return B.START == START; });
  if (FOUND != CACHE.end()) {
    CACHE.splice(CACHE.begin(), CACHE, FOUND);
    return &CACHE.front();
  }
  if (CACHE.size() < BLOCKS) {
    CACHE.emplace_front();
    CACHE.front().DATA.resize(BLOCK);
    STATS.CACHE_BYTES += BLOCK;
  } else {
    CACHE.splice(CACHE.begin(), CACHE, std::prev(CACHE.end()));
  }
  Block &B = CACHE.front();
  B.START = ~0ull;
  const int64_t GOT = read_image(START, B.DATA.data(), BLOCK);
  if (GOT < 0) return nullptr;
  B.START = START;
  B.SIZE = static_cast<uint32_t>(GOT);
  return &B;
}

void *open_file(void *USER) { return new Open{*static_cast<const Extent *>(USER), 0}; }

void close_file(void *HANDLE) { delete static_cast<Open *>(HANDLE); }

int64_t seek_file(void *HANDLE, int64_t OFFSET, int32_t WHENCE) {
  Open *FILE = static_cast<Open *>(HANDLE);
  const int64_t FROM = WHENCE == 1 ? FILE->AT : WHENCE == 2 ? FILE->FILE.SIZE : 0;
  if (FROM + OFFSET < 0) return -1;
  FILE->AT = FROM + OFFSET;
  return FILE->AT;
}

int64_t read_file(void *HANDLE, uint8_t *DEST, size_t SIZE) {
  Open *FILE = static_cast<Open *>(HANDLE);
  if (FILE->AT >= FILE->FILE.SIZE) return 0;
  SIZE = std::min<size_t>(SIZE, static_cast<size_t>(FILE->FILE.SIZE - FILE->AT));
  std::lock_guard<std::mutex> LOCK(MUTEX);
  STATS.READS++;
  size_t DONE = 0;
  while (DONE < SIZE) {
    const uint64_t AT = uint64_t(FILE->FILE.START) + static_cast<uint64_t>(FILE->AT);
    const uint32_t INSIDE = static_cast<uint32_t>(AT % BLOCK);
    const size_t LEFT = SIZE - DONE;
    size_t PART;
    if (LEFT >= BLOCK) {
      // up to the last whole block without the cache
      PART = INSIDE + LEFT - (INSIDE + LEFT) % BLOCK - INSIDE;
      if (read_image(AT, DEST + DONE, PART) != static_cast<int64_t>(PART)) return -1;
    } else {
      const Block *B = block_at(AT - INSIDE);
      if (!B || B->SIZE <= INSIDE) return -1;
      PART = std::min<size_t>(LEFT, B->SIZE - INSIDE);
      std::memcpy(DEST + DONE, B->DATA.data() + INSIDE, PART);
    }
    DONE += PART;
    FILE->AT += static_cast<int64_t>(PART);
  }
  STATS.BYTES += DONE;
  return static_cast<int64_t>(DONE);
}

// the header and the file table are where the disc has them, byte for byte, and every file ends inside the image
bool holds_disc(const NodPartitionMeta &META) {
  if (META.raw_boot.size < 0x440 || META.raw_fst.size < 12) return false;
  std::vector<uint8_t> SAME(std::max(META.raw_boot.size, META.raw_fst.size));
  const auto EQUAL = [&](uint64_t AT, const NodBlob &BLOB) {
    return read_image(AT, SAME.data(), BLOB.size) == static_cast<int64_t>(BLOB.size) && std::memcmp(SAME.data(), BLOB.data, BLOB.size) == 0;
  };
  return EQUAL(0, META.raw_boot) && EQUAL(be32(META.raw_boot.data + 0x424), META.raw_fst);
}

// FEPOR_TEST_DISC_COMPARE=1 reads every file both ways at the start
void compare_all(const std::vector<uint32_t> &ENTRIES) {
  unsigned int OTHER = 0;
  std::vector<uint8_t> OURS(1 << 20), THEIRS(1 << 20);
  for (size_t i = 0; i < ENTRIES.size(); i++) {
    NodHandle *FILE = nullptr;
    bool SAME = nod_partition_open_file(aurora::dvd::impl::s_partition, ENTRIES[i], &FILE) == NOD_RESULT_OK;
    // odd sizes, so the reads start and end inside the blocks as well
    size_t PART = 1000 + i * 977 % 900000;
    Open DIRECT{EXTENTS[i], 0};
    for (uint32_t AT = 0; SAME && AT < EXTENTS[i].SIZE;) {
      const int64_t GOT = read_file(&DIRECT, OURS.data(), PART);
      int64_t HAS = 0;
      while (HAS < GOT) {
        const int64_t MORE = nod_read(FILE, THEIRS.data() + HAS, static_cast<size_t>(GOT - HAS));
        if (MORE <= 0) break;
        HAS += MORE;
      }
      SAME = GOT > 0 && HAS == GOT && std::memcmp(OURS.data(), THEIRS.data(), static_cast<size_t>(GOT)) == 0;
      AT += static_cast<uint32_t>(std::max<int64_t>(GOT, 0));
    }
    if (FILE) nod_free(FILE);
    OTHER += !SAME;
  }
  std::printf("fepor: disc files compared %zu different %u\n", ENTRIES.size(), OTHER);
}

} // namespace

extern "C" {

void fepor_disc_direct_open(const char *PATH) {
  const char *NOD = std::getenv("FEPOR_TEST_DISC_NOD");
  if (NOD && NOD[0] == '1') return;
  NodPartitionMeta META{};
  if (!aurora::dvd::impl::s_partition || nod_partition_meta(aurora::dvd::impl::s_partition, &META) != NOD_RESULT_OK) return;
  std::vector<std::string> NAMES;
  std::vector<uint32_t> ENTRIES;
  {
    std::lock_guard<std::mutex> LOCK(MUTEX);
    IMAGE = SDL_IOFromFile(PATH, "rb");
    if (!IMAGE) return;
    const uint64_t LENGTH = static_cast<uint64_t>(std::max<Sint64>(SDL_GetIOSize(IMAGE), 0));
    const uint8_t *TABLE = META.raw_fst.data;
    const uint32_t COUNT = META.raw_fst.size >= 12 ? be32(TABLE + 8) : 0;
    bool GOOD = holds_disc(META) && COUNT <= META.raw_fst.size / 12;
    // the directories a file is in, with the entry each ends before
    std::vector<std::pair<uint32_t, std::string>> INSIDE = {{COUNT, "/"}};
    for (uint32_t i = 1; GOOD && i < COUNT; i++) {
      while (INSIDE.size() > 1 && i >= INSIDE.back().first) INSIDE.pop_back();
      const uint8_t *ENTRY = TABLE + size_t(i) * 12;
      const size_t NAME_AT = size_t(COUNT) * 12 + (be32(ENTRY) & 0xFFFFFF);
      if (NAME_AT >= META.raw_fst.size || !std::memchr(TABLE + NAME_AT, 0, META.raw_fst.size - NAME_AT)) {
        GOOD = false;
        break;
      }
      const std::string NAME = INSIDE.back().second + reinterpret_cast<const char *>(TABLE + NAME_AT);
      if (ENTRY[0] != 0) {
        INSIDE.emplace_back(be32(ENTRY + 8), NAME + "/");
        continue;
      }
      const Extent FILE{be32(ENTRY + 4), be32(ENTRY + 8)};
      GOOD = uint64_t(FILE.START) + FILE.SIZE <= LENGTH;
      EXTENTS.push_back(FILE);
      NAMES.push_back(NAME);
      ENTRIES.push_back(i);
    }
    if (!GOOD) {
      EXTENTS.clear();
      SDL_CloseIO(IMAGE);
      IMAGE = nullptr;
      std::puts("fepor: the disc image is packed, aurora unpacks it");
      return;
    }
    STATS.FILES = static_cast<unsigned int>(EXTENTS.size());
  }
  if (const char *COMPARE = std::getenv("FEPOR_TEST_DISC_COMPARE"); COMPARE && COMPARE[0] == '1') compare_all(ENTRIES);
  const AuroraOverlayCallbacks CALLS{open_file, close_file, read_file, seek_file};
  aurora_dvd_overlay_callbacks(&CALLS);
  std::vector<AuroraOverlayFile> FILES;
  for (size_t i = 0; i < EXTENTS.size(); i++) FILES.push_back({NAMES[i].c_str(), &EXTENTS[i], EXTENTS[i].SIZE});
  aurora_dvd_overlay_files(FILES.data(), FILES.size(), nullptr);
}

void fepor_disc_direct_close(void) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  if (IMAGE) SDL_CloseIO(IMAGE);
  IMAGE = nullptr;
  CACHE.clear();
}

int fepor_disc_complete(char *NAME, size_t SIZE) {
  NodPartitionMeta META{};
  if (!aurora::dvd::impl::s_partition || nod_partition_meta(aurora::dvd::impl::s_partition, &META) != NOD_RESULT_OK || META.raw_fst.size < 12) return 0;
  const uint8_t *TABLE = META.raw_fst.data;
  const uint32_t COUNT = std::min<uint32_t>(be32(TABLE + 8), static_cast<uint32_t>(META.raw_fst.size / 12));
  uint32_t LAST = 0;
  uint64_t END = 0;
  for (uint32_t i = 1; i < COUNT; i++) {
    const uint8_t *ENTRY = TABLE + size_t(i) * 12;
    const uint64_t STOP = uint64_t(be32(ENTRY + 4)) + be32(ENTRY + 8);
    if (ENTRY[0] == 0 && be32(ENTRY + 8) != 0 && STOP > END) {
      LAST = i;
      END = STOP;
    }
  }
  if (!LAST) return 1;
  const uint8_t *ENTRY = TABLE + size_t(LAST) * 12;
  const size_t NAME_AT = size_t(COUNT) * 12 + (be32(ENTRY) & 0xFFFFFF);
  std::snprintf(NAME, SIZE, "%.*s", static_cast<int>(NAME_AT < META.raw_fst.size ? META.raw_fst.size - NAME_AT : 0), reinterpret_cast<const char *>(TABLE + NAME_AT));
  NodHandle *FILE = nullptr;
  uint8_t BYTE;
  const bool GOOD = nod_partition_open_file(aurora::dvd::impl::s_partition, LAST, &FILE) == NOD_RESULT_OK &&
    nod_seek(FILE, static_cast<int64_t>(be32(ENTRY + 8)) - 1, 0) >= 0 && nod_read(FILE, &BYTE, 1) == 1;
  if (FILE) nod_free(FILE);
  return GOOD;
}

static std::atomic<bool> WATCHED{false};
static std::atomic<bool> WATCH_BOX{false};

void fepor_disc_watch(int ON, int BOX) {
  WATCH_BOX.store(BOX != 0);
  WATCHED.store(ON != 0);
}

void fepor_disc_read_result(const DVDFileInfo *INFO, s32 RESULT) {
  // a file that was closed meanwhile and a request that names no memory fail as well, the game lives with those
  if (RESULT != DVD_RESULT_FATAL_ERROR || !INFO->auroraHandle || !INFO->cb.addr || static_cast<s32>(INFO->cb.length) < 0 ||
      static_cast<s32>(INFO->cb.offset) < 0) {
    return;
  }
  if (!WATCHED.exchange(false)) return;
  const char *TEXT = "The disc image can't be read any more. It is damaged or no longer there.";
  std::fprintf(stderr, "fepor: %s\n", TEXT);
  if (WATCH_BOX.load()) fepor_disc_error_box(TEXT);
  fepor_end_process(1);
}

void fepor_disc_direct_stats(FeporDiscDirectStats *OUT) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  *OUT = STATS;
}

} // extern "C"
