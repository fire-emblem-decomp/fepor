#include "game/port_dol_data.h"
#include "game/port_boot.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#ifndef _WIN32
#include <sys/mman.h>
#include <unistd.h>
#endif

// aurora's dvd implementation exposes the opened disc's main.dol bytes directly in memory
extern "C" const u8 *DVDGetDOLLocation(s32 *OUT_SIZE);

namespace {

constexpr size_t DOL_HEADER_SIZE = 0x100;
constexpr int DOL_SECTION_COUNT = 18;

struct DolSection {
  u32 FILE_OFF;
  u32 LOAD_ADDR;
  u32 SIZE;
};

struct DolImage {
  const u8 *BYTES = nullptr;
  size_t SIZE = 0;
  DolSection SECTIONS[DOL_SECTION_COUNT] = {};
};

// never freed, a game thread may still read a text while the program ends
u8 *RODATA_COPY = nullptr;
u32 RODATA_SIZE = 0;
u32 RODATA_BASE = 0;
std::vector<void (*)(void)> CTORS;
std::vector<FeporDolSymbol> SYMBOLS;
bool LOADED = false;

u16 be16(const u8 *P) { return static_cast<u16>((u16(P[0]) << 8) | u16(P[1])); }

u32 be32(const u8 *P) {
  return (u32(P[0]) << 24) | (u32(P[1]) << 16) | (u32(P[2]) << 8) | u32(P[3]);
}

u64 be64(const u8 *P) { return (u64(be32(P)) << 32) | u64(be32(P + 4)); }

void set_error(char *OUT, size_t SIZE, const std::string &MSG) {
  std::fprintf(stderr, "fepor: %s\n", MSG.c_str());
  if (OUT && SIZE > 0) {
    std::snprintf(OUT, SIZE, "%s", MSG.c_str());
  }
}

// self-contained sha-1 for verifying the gfep01 dol without extra dependencies
u32 rol32(u32 VALUE, unsigned int BITS) { return (VALUE << BITS) | (VALUE >> (32 - BITS)); }

std::string sha1_hex(const u8 *DATA, size_t LENGTH) {
  u32 H[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u};
  const auto process_block = [&](const u8 *BLOCK) {
    u32 W[80];
    for (int i = 0; i < 16; i++) W[i] = be32(BLOCK + i * 4);
    for (int i = 16; i < 80; i++) W[i] = rol32(W[i - 3] ^ W[i - 8] ^ W[i - 14] ^ W[i - 16], 1);
    u32 A = H[0], B = H[1], C = H[2], D = H[3], E = H[4];
    for (int i = 0; i < 80; i++) {
      u32 F, K;
      if (i < 20) {
        F = (B & C) | ((~B) & D);
        K = 0x5A827999u;
      } else if (i < 40) {
        F = B ^ C ^ D;
        K = 0x6ED9EBA1u;
      } else if (i < 60) {
        F = (B & C) | (B & D) | (C & D);
        K = 0x8F1BBCDCu;
      } else {
        F = B ^ C ^ D;
        K = 0xCA62C1D6u;
      }
      const u32 TEMP = rol32(A, 5) + F + E + K + W[i];
      E = D;
      D = C;
      C = rol32(B, 30);
      B = A;
      A = TEMP;
    }
    H[0] += A;
    H[1] += B;
    H[2] += C;
    H[3] += D;
    H[4] += E;
  };

  size_t POS = 0;
  while (POS + 64 <= LENGTH) {
    process_block(DATA + POS);
    POS += 64;
  }
  u8 TAIL[128] = {};
  const size_t REM = LENGTH - POS;
  if (REM) std::memcpy(TAIL, DATA + POS, REM);
  TAIL[REM] = 0x80;
  const size_t TOTAL_TAIL = (REM + 9 <= 64) ? 64 : 128;
  const u64 BIT_LEN = static_cast<u64>(LENGTH) * 8;
  for (int i = 0; i < 8; i++) {
    TAIL[TOTAL_TAIL - 8 + i] = static_cast<u8>((BIT_LEN >> (56 - i * 8)) & 0xFF);
  }
  process_block(TAIL);
  if (TOTAL_TAIL == 128) process_block(TAIL + 64);

  char HEX[41];
  std::snprintf(HEX, sizeof(HEX), "%08x%08x%08x%08x%08x", H[0], H[1], H[2], H[3], H[4]);
  return std::string(HEX);
}

bool parse_dol(const u8 *BYTES, size_t SIZE, DolImage &OUT) {
  if (!BYTES || SIZE < DOL_HEADER_SIZE) return false;
  OUT.BYTES = BYTES;
  OUT.SIZE = SIZE;
  for (int i = 0; i < DOL_SECTION_COUNT; i++) {
    const u32 OFF = be32(BYTES + 0x00 + i * 4);
    const u32 ADDR = be32(BYTES + 0x48 + i * 4);
    const u32 LEN = be32(BYTES + 0x90 + i * 4);
    if (LEN && (static_cast<size_t>(OFF) > SIZE || static_cast<size_t>(LEN) > SIZE - OFF)) {
      return false;
    }
    OUT.SECTIONS[i] = {OFF, ADDR, LEN};
  }
  return true;
}

const u8 *dol_slice(const DolImage &DOL, u32 ADDR, u32 SIZE) {
  for (int i = 0; i < DOL_SECTION_COUNT; i++) {
    const DolSection &S = DOL.SECTIONS[i];
    if (S.SIZE == 0) continue;
    if (ADDR >= S.LOAD_ADDR && ADDR - S.LOAD_ADDR <= S.SIZE && SIZE <= S.SIZE - (ADDR - S.LOAD_ADDR)) {
      return DOL.BYTES + S.FILE_OFF + (ADDR - S.LOAD_ADDR);
    }
  }
  return nullptr;
}

void build_symbol_table() {
  SYMBOLS.clear();
  SYMBOLS.reserve(FEPOR_DOL_SYMBOL_COUNT + 2500);
  for (u32 i = 0; i < FEPOR_DOL_SYMBOL_COUNT; i++) {
    if (FEPOR_DOL_SYMBOLS[i].DOL_ADDR && FEPOR_DOL_SYMBOLS[i].HOST_PTR) {
      SYMBOLS.push_back(FEPOR_DOL_SYMBOLS[i]);
    }
  }
  for (u32 g = 0; g < FEPOR_DOL_GROUP_COUNT; g++) {
    const FeporDolGroup &G = FEPOR_DOL_GROUPS[g];
    for (u32 i = 0; i < G.COUNT; i++) {
      if (G.OBJECTS[i].DOL_ADDR && G.OBJECTS[i].HOST_PTR) {
        SYMBOLS.push_back({G.OBJECTS[i].DOL_ADDR, G.OBJECTS[i].HOST_PTR});
      }
    }
  }
  std::sort(SYMBOLS.begin(), SYMBOLS.end(),
            [](const FeporDolSymbol &A, const FeporDolSymbol &B) { return A.DOL_ADDR < B.DOL_ADDR; });
}

void *lookup_symbol(u32 ADDR) {
  const auto IT = std::lower_bound(
      SYMBOLS.begin(), SYMBOLS.end(), ADDR,
      [](const FeporDolSymbol &ENTRY, u32 KEY) { return ENTRY.DOL_ADDR < KEY; });
  if (IT != SYMBOLS.end() && IT->DOL_ADDR == ADDR) return IT->HOST_PTR;
  if (ADDR >= RODATA_BASE && (ADDR - RODATA_BASE) < RODATA_SIZE) {
    return RODATA_COPY + (ADDR - RODATA_BASE);
  }
  return nullptr;
}

bool apply_fields(const FeporDolObject &OBJ, const u8 *DOL_BASE, u32 DOL_OFF, u8 *HOST_BASE, u32 HOST_OFF,
                  const FeporDolField *FIELDS, u32 COUNT, std::string &ERROR) {
  for (u32 i = 0; i < COUNT; i++) {
    const FeporDolField &F = FIELDS[i];
    const u32 D_AT = DOL_OFF + F.DOL_OFF;
    const u32 H_AT = HOST_OFF + F.HOST_OFF;
    switch (F.KIND) {
    case FEPOR_FIELD_BYTES: {
      const u32 LEN = F.COUNT * F.HOST_STRIDE;
      if (D_AT + LEN > OBJ.DOL_SIZE || H_AT + LEN > OBJ.HOST_SIZE) {
        ERROR = std::string("bounds error loading bytes for ") + OBJ.NAME;
        return false;
      }
      std::memcpy(HOST_BASE + H_AT, DOL_BASE + D_AT, LEN);
      break;
    }
    case FEPOR_FIELD_U16: {
      if (D_AT + F.COUNT * 2 > OBJ.DOL_SIZE || H_AT + F.COUNT * 2 > OBJ.HOST_SIZE) {
        ERROR = std::string("bounds error loading u16 for ") + OBJ.NAME;
        return false;
      }
      for (u32 k = 0; k < F.COUNT; k++) {
        const u16 V = be16(DOL_BASE + D_AT + k * 2);
        std::memcpy(HOST_BASE + H_AT + k * 2, &V, 2);
      }
      break;
    }
    case FEPOR_FIELD_U32: {
      if (D_AT + F.COUNT * 4 > OBJ.DOL_SIZE || H_AT + F.COUNT * 4 > OBJ.HOST_SIZE) {
        ERROR = std::string("bounds error loading u32 for ") + OBJ.NAME;
        return false;
      }
      for (u32 k = 0; k < F.COUNT; k++) {
        const u32 V = be32(DOL_BASE + D_AT + k * 4);
        std::memcpy(HOST_BASE + H_AT + k * 4, &V, 4);
      }
      break;
    }
    case FEPOR_FIELD_U64: {
      if (D_AT + F.COUNT * 8 > OBJ.DOL_SIZE || H_AT + F.COUNT * 8 > OBJ.HOST_SIZE) {
        ERROR = std::string("bounds error loading u64 for ") + OBJ.NAME;
        return false;
      }
      for (u32 k = 0; k < F.COUNT; k++) {
        const u64 V = be64(DOL_BASE + D_AT + k * 8);
        std::memcpy(HOST_BASE + H_AT + k * 8, &V, 8);
      }
      break;
    }
    case FEPOR_FIELD_PTR: {
      const size_t PSZ = sizeof(void *);
      if (D_AT + F.COUNT * 4 > OBJ.DOL_SIZE || H_AT + F.COUNT * PSZ > OBJ.HOST_SIZE) {
        ERROR = std::string("bounds error loading pointer for ") + OBJ.NAME;
        return false;
      }
      for (u32 k = 0; k < F.COUNT; k++) {
        const u32 ADDR = be32(DOL_BASE + D_AT + k * 4);
        void *PTR = nullptr;
        if (ADDR != 0) {
          PTR = lookup_symbol(ADDR);
          if (!PTR) {
            char BUF[160];
            std::snprintf(BUF, sizeof(BUF), "unresolved dol pointer 0x%08x in %s+0x%x", ADDR, OBJ.NAME, D_AT + k * 4);
            ERROR = BUF;
            return false;
          }
        }
        std::memcpy(HOST_BASE + H_AT + k * PSZ, &PTR, PSZ);
      }
      break;
    }
    case FEPOR_FIELD_PROCWORD: {
      const size_t WSZ = sizeof(uintptr_t);
      if (D_AT + F.COUNT * 4 > OBJ.DOL_SIZE || H_AT + F.COUNT * WSZ > OBJ.HOST_SIZE) {
        ERROR = std::string("bounds error loading proc word for ") + OBJ.NAME;
        return false;
      }
      for (u32 k = 0; k < F.COUNT; k++) {
        const u32 W = be32(DOL_BASE + D_AT + k * 4);
        uintptr_t OUT = static_cast<uintptr_t>(W);
        if (W >= 0x80003100u && W < 0x80400000u) {
          void *PTR = lookup_symbol(W);
          if (!PTR) {
            char BUF[160];
            std::snprintf(BUF, sizeof(BUF), "unresolved proc word 0x%08x in %s+0x%x", W, OBJ.NAME, D_AT + k * 4);
            ERROR = BUF;
            return false;
          }
          OUT = reinterpret_cast<uintptr_t>(PTR);
        }
        std::memcpy(HOST_BASE + H_AT + k * WSZ, &OUT, WSZ);
      }
      break;
    }
    case FEPOR_FIELD_REPEAT: {
      if (i + 1 + F.SUB_OPS > COUNT) {
        ERROR = std::string("malformed repeat descriptor for ") + OBJ.NAME;
        return false;
      }
      for (u32 k = 0; k < F.COUNT; k++) {
        if (!apply_fields(OBJ, DOL_BASE, D_AT + k * F.DOL_STRIDE, HOST_BASE, H_AT + k * F.HOST_STRIDE,
                          FIELDS + i + 1, F.SUB_OPS, ERROR)) {
          return false;
        }
      }
      i += F.SUB_OPS;
      break;
    }
    default:
      ERROR = std::string("unknown field kind in ") + OBJ.NAME;
      return false;
    }
  }
  return true;
}

// for tests: what the load left in memory. a linker that puts two objects in one place, or a write to one that is still to be loaded, shows here
bool check_objects(const DolImage &DOL) {
  struct Range {
    const u8 *START;
    const FeporDolObject *OBJECT;
  };
  std::vector<Range> RANGES;
  std::vector<u8> EXPECTED;
  std::string ERROR;
  u32 WRONG = 0;
  for (u32 g = 0; g < FEPOR_DOL_GROUP_COUNT; g++) {
    for (u32 i = 0; i < FEPOR_DOL_GROUPS[g].COUNT; i++) {
      const FeporDolObject &O = FEPOR_DOL_GROUPS[g].OBJECTS[i];
      RANGES.push_back({static_cast<const u8 *>(O.HOST_PTR), &O});
      EXPECTED.assign(O.HOST_SIZE, 0);
      const u8 *SRC = O.FIELD_COUNT ? dol_slice(DOL, O.DOL_ADDR, O.DOL_SIZE) : nullptr;
      if ((SRC && !apply_fields(O, SRC, 0, EXPECTED.data(), 0, O.FIELDS, O.FIELD_COUNT, ERROR)) ||
          std::memcmp(EXPECTED.data(), O.HOST_PTR, O.HOST_SIZE) != 0) {
        std::printf("fepor: data check: %s differs\n", O.NAME);
        WRONG++;
      }
    }
  }
  std::sort(RANGES.begin(), RANGES.end(), [](const Range &A, const Range &B) { return A.START < B.START; });
  u32 SHARED = 0;
  for (size_t i = 1; i < RANGES.size(); i++) {
    if (RANGES[i - 1].START + RANGES[i - 1].OBJECT->HOST_SIZE > RANGES[i].START) {
      std::printf("fepor: data check: %s and %s share memory\n", RANGES[i - 1].OBJECT->NAME, RANGES[i].OBJECT->NAME);
      SHARED++;
    }
  }
  std::printf("fepor: data check of %zu objects, %u differ, %u share memory\n", RANGES.size(), WRONG, SHARED);
  if (WRONG == 0 && SHARED == 0) std::puts("fepor: data check passed");
  return WRONG == 0 && SHARED == 0;
}

#ifndef _WIN32
struct PageSpan {
  uintptr_t START;
  size_t LENGTH;
};

std::vector<PageSpan> collect_const_pages() {
  const long PG_RAW = sysconf(_SC_PAGESIZE);
  const uintptr_t PG = PG_RAW > 0 ? static_cast<uintptr_t>(PG_RAW) : 4096;
  std::vector<std::pair<uintptr_t, uintptr_t>> RANGES;
  for (u32 g = 0; g < FEPOR_DOL_GROUP_COUNT; g++) {
    const FeporDolGroup &G = FEPOR_DOL_GROUPS[g];
    for (u32 i = 0; i < G.COUNT; i++) {
      const FeporDolObject &O = G.OBJECTS[i];
      if ((O.FLAGS & FEPOR_OBJ_CONST) == 0 || !O.HOST_PTR || !O.HOST_SIZE || !O.FIELD_COUNT) continue;
      const uintptr_t LO = reinterpret_cast<uintptr_t>(O.HOST_PTR) & ~(PG - 1);
      const uintptr_t HI = (reinterpret_cast<uintptr_t>(O.HOST_PTR) + O.HOST_SIZE + PG - 1) & ~(PG - 1);
      RANGES.push_back({LO, HI});
    }
  }
  std::sort(RANGES.begin(), RANGES.end());
  std::vector<PageSpan> MERGED;
  for (const auto &R : RANGES) {
    if (!MERGED.empty() && R.first <= MERGED.back().START + MERGED.back().LENGTH) {
      const uintptr_t END = std::max(MERGED.back().START + MERGED.back().LENGTH, R.second);
      MERGED.back().LENGTH = END - MERGED.back().START;
    } else {
      MERGED.push_back({R.first, R.second - R.first});
    }
  }
  return MERGED;
}

bool set_pages_prot(const std::vector<PageSpan> &SPANS, int PROT) {
  for (const PageSpan &S : SPANS) {
    if (mprotect(reinterpret_cast<void *>(S.START), S.LENGTH, PROT) != 0) return false;
  }
  return true;
}
#endif

} // namespace

extern "C" {

int fepor_dol_data_load(const char *DOL_PATH, char *ERR_OUT, size_t ERR_SIZE) {
  if (LOADED) return 1;
  std::vector<u8> FILE_BUF;
  const u8 *RAW_BYTES = nullptr;
  size_t RAW_SIZE = 0;

  if (DOL_PATH && *DOL_PATH) {
    std::ifstream IN(std::filesystem::u8path(DOL_PATH), std::ios::binary);
    if (!IN) {
      set_error(ERR_OUT, ERR_SIZE, std::string("could not open DOL file: ") + DOL_PATH);
      return 0;
    }
    FILE_BUF.assign(std::istreambuf_iterator<char>(IN), std::istreambuf_iterator<char>());
    RAW_BYTES = FILE_BUF.data();
    RAW_SIZE = FILE_BUF.size();
  } else {
    s32 DOL_LEN = 0;
    RAW_BYTES = DVDGetDOLLocation(&DOL_LEN);
    RAW_SIZE = DOL_LEN > 0 ? static_cast<size_t>(DOL_LEN) : 0;
    if (!RAW_BYTES || !RAW_SIZE) {
      set_error(ERR_OUT, ERR_SIZE, "could not read main.dol from the opened disc image");
      return 0;
    }
  }

  const std::string ACTUAL_SHA1 = sha1_hex(RAW_BYTES, RAW_SIZE);
  if (ACTUAL_SHA1 != FEPOR_DOL_SHA1) {
    set_error(ERR_OUT, ERR_SIZE,
              "The game's program (main.dol) is not the original one of GFEP01 (PAL). Use an unchanged disc image, or add --dol with the "
              "path of the original main.dol. SHA-1 " + ACTUAL_SHA1 + ", expected " + std::string(FEPOR_DOL_SHA1));
    return 0;
  }

  DolImage DOL;
  if (!parse_dol(RAW_BYTES, RAW_SIZE, DOL)) {
    set_error(ERR_OUT, ERR_SIZE, "invalid main.dol header");
    return 0;
  }

  // copy .rodata verbatim so pointers to unnamed .rodata strings resolve directly into it
  const u8 *RODATA_SRC = dol_slice(DOL, FEPOR_DOL_RODATA_ADDR, FEPOR_DOL_RODATA_SIZE);
  if (!RODATA_SRC) {
    set_error(ERR_OUT, ERR_SIZE, "main.dol is missing the expected .rodata section");
    return 0;
  }
  RODATA_BASE = FEPOR_DOL_RODATA_ADDR;
  RODATA_SIZE = FEPOR_DOL_RODATA_SIZE;
  if (!RODATA_COPY) RODATA_COPY = new u8[RODATA_SIZE];
  std::memcpy(RODATA_COPY, RODATA_SRC, RODATA_SIZE);

  build_symbol_table();

#ifndef _WIN32
  const std::vector<PageSpan> CONST_PAGES = collect_const_pages();
  if (!CONST_PAGES.empty() && !set_pages_prot(CONST_PAGES, PROT_READ | PROT_WRITE)) {
    set_error(ERR_OUT, ERR_SIZE, "failed to make rodata pages writable during DOL load");
    return 0;
  }
#endif

  u32 OBJECTS_LOADED = 0;
  std::string ERR;
  bool OK = true;
  for (u32 g = 0; OK && g < FEPOR_DOL_GROUP_COUNT; g++) {
    const FeporDolGroup &G = FEPOR_DOL_GROUPS[g];
    for (u32 i = 0; OK && i < G.COUNT; i++) {
      const FeporDolObject &O = G.OBJECTS[i];
      if (!O.FIELD_COUNT) continue;
      const u8 *SRC = dol_slice(DOL, O.DOL_ADDR, O.DOL_SIZE);
      if (!SRC) {
        char BUF[160];
        std::snprintf(BUF, sizeof(BUF), "object %s (0x%08x, size 0x%x) is outside main.dol", O.NAME, O.DOL_ADDR,
                      O.DOL_SIZE);
        ERR = BUF;
        OK = false;
        break;
      }
      OK = apply_fields(O, SRC, 0, static_cast<u8 *>(O.HOST_PTR), 0, O.FIELDS, O.FIELD_COUNT, ERR);
      if (OK) OBJECTS_LOADED++;
    }
  }

#ifndef _WIN32
  if (!CONST_PAGES.empty()) {
    set_pages_prot(CONST_PAGES, PROT_READ);
  }
#endif

  if (!OK) {
    set_error(ERR_OUT, ERR_SIZE, ERR);
    return 0;
  }

  // resolve the null-terminated .ctors table from main.dol
  CTORS.clear();
  for (u32 OFF = 0;; OFF += 4) {
    const u8 *SLOT = dol_slice(DOL, FEPOR_DOL_CTORS_ADDR + OFF, 4);
    if (!SLOT) {
      set_error(ERR_OUT, ERR_SIZE, "constructor table runs past the end of .ctors in main.dol");
      return 0;
    }
    const u32 ADDR = be32(SLOT);
    if (ADDR == 0) break;
    void *FN = lookup_symbol(ADDR);
    if (!FN) {
      char BUF[128];
      std::snprintf(BUF, sizeof(BUF), "unresolved constructor 0x%08x at .ctors+0x%x", ADDR, OFF);
      set_error(ERR_OUT, ERR_SIZE, BUF);
      return 0;
    }
    CTORS.push_back(reinterpret_cast<void (*)(void)>(FN));
  }

  const char *TEST = std::getenv("FEPOR_TEST_DATA_CHECK");
  if (TEST && TEST[0] == '1' && !check_objects(DOL)) {
    set_error(ERR_OUT, ERR_SIZE, "the static data is not what main.dol holds");
    return 0;
  }

  LOADED = true;
  std::printf("fepor: loaded %u static data objects and %zu constructors from main.dol\n", OBJECTS_LOADED,
              CTORS.size());
  return 1;
}

void fepor_run_constructors(void) {
  for (void (*FN)(void) : CTORS) {
    FN();
  }
}

} // extern "C"
