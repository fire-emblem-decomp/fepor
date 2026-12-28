// names addresses through the pdb on windows and the executable's symbol table on linux, for the process log, the crash
// and stall reports and the diff tracing in port_state.cpp
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

#include "game/port_platform.h"

#include <atomic>

static std::atomic<unsigned int> LOOKUPS{0};
extern "C" unsigned int fepor_symbol_lookups(void) { return LOOKUPS; }

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>

namespace {
std::mutex LOCK;
HANDLE SYMBOLS;

// the caller holds the lock
bool init_symbols() {
  if (!SYMBOLS) {
    HANDLE PROCESS = GetCurrentProcess();
    if (!DuplicateHandle(PROCESS, PROCESS, PROCESS, &SYMBOLS, 0, FALSE, DUPLICATE_SAME_ACCESS)) return false;
    if (!SymInitialize(SYMBOLS, nullptr, TRUE)) {
      CloseHandle(SYMBOLS);
      SYMBOLS = nullptr;
      return false;
    }
  }
  return true;
}
}

extern "C" int fepor_symbol_lookup(const void *ADDRESS, char *NAME, size_t SIZE, unsigned long long *OFFSET) {
  LOOKUPS++;
  std::lock_guard<std::mutex> GUARD(LOCK);
  if (!init_symbols()) return 0;
  alignas(SYMBOL_INFO) unsigned char STORAGE[sizeof(SYMBOL_INFO) + MAX_SYM_NAME] = {};
  SYMBOL_INFO *SYMBOL = reinterpret_cast<SYMBOL_INFO *>(STORAGE);
  SYMBOL->SizeOfStruct = sizeof(*SYMBOL);
  SYMBOL->MaxNameLen = MAX_SYM_NAME;
  DWORD64 DISPLACEMENT;
  if (!SymFromAddr(SYMBOLS, reinterpret_cast<DWORD64>(ADDRESS), &DISPLACEMENT, SYMBOL)) return 0;
  std::snprintf(NAME, SIZE, "%s", SYMBOL->Name);
  if (OFFSET) *OFFSET = DISPLACEMENT;
  return 1;
}

const char *fepor_type_name(const std::type_info &TYPE) {
  return TYPE.name();
}

extern "C" size_t fepor_stack_symbols(char (*NAMES)[96], size_t MAX) {
  void *FRAMES[16];
  const USHORT COUNT = CaptureStackBackTrace(1, 16, FRAMES, nullptr);
  size_t USED = 0;
  for (USHORT i = 0; i < COUNT && USED < MAX; ++i) {
    if (!fepor_symbol_lookup(FRAMES[i], NAMES[USED], 96, nullptr)) std::snprintf(NAMES[USED], 96, "?%p", FRAMES[i]);
    USED++;
  }
  return USED;
}

#else

#include <algorithm>
#include <cxxabi.h>
#include <elf.h>
#include <execinfo.h>
#include <fcntl.h>
#include <link.h>
#include <map>
#include <string>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

namespace {

struct Symbol {
  std::uintptr_t ADDRESS;
  std::uintptr_t SIZE;
  const char *NAME;
  bool GLOBAL;
};

// the executable's .symtab, which also names statics. read once and never freed, the names point into the mapping
std::vector<Symbol> *read_symbols() {
  auto *TABLE = new std::vector<Symbol>;
  const int FD = open("/proc/self/exe", O_RDONLY);
  struct stat STAT;
  if (FD < 0 || fstat(FD, &STAT) != 0) return TABLE;
  void *MAP = mmap(nullptr, STAT.st_size, PROT_READ, MAP_PRIVATE, FD, 0);
  close(FD);
  if (MAP == MAP_FAILED) return TABLE;
  const char *BASE = static_cast<const char *>(MAP);
  const auto *HEADER = reinterpret_cast<const ElfW(Ehdr) *>(BASE);
  const auto *SECTIONS = reinterpret_cast<const ElfW(Shdr) *>(BASE + HEADER->e_shoff);
  // the first object dl_iterate_phdr reports is the executable, its address is the load bias
  std::uintptr_t BIAS = 0;
  dl_iterate_phdr(
      [](struct dl_phdr_info *INFO, size_t, void *DATA) {
        *static_cast<std::uintptr_t *>(DATA) = INFO->dlpi_addr;
        return 1;
      },
      &BIAS);
  for (int i = 0; i < HEADER->e_shnum; ++i) {
    if (SECTIONS[i].sh_type != SHT_SYMTAB) continue;
    const auto *SYMBOLS = reinterpret_cast<const ElfW(Sym) *>(BASE + SECTIONS[i].sh_offset);
    const char *STRINGS = BASE + SECTIONS[SECTIONS[i].sh_link].sh_offset;
    const size_t COUNT = SECTIONS[i].sh_size / sizeof(ElfW(Sym));
    for (size_t k = 0; k < COUNT; ++k) {
      const ElfW(Sym) &SYM = SYMBOLS[k];
      const unsigned TYPE = SYM.st_info & 0xF;
      if ((TYPE != STT_FUNC && TYPE != STT_OBJECT) || SYM.st_shndx == SHN_UNDEF || SYM.st_shndx >= SHN_LORESERVE ||
          !SYM.st_value) continue;
      TABLE->push_back({BIAS + SYM.st_value, SYM.st_size, STRINGS + SYM.st_name, (SYM.st_info >> 4) != STB_LOCAL});
    }
  }
  // among names for one address the global one comes last, which the search below lands on
  std::sort(TABLE->begin(), TABLE->end(), [](const Symbol &A, const Symbol &B) {
    return A.ADDRESS != B.ADDRESS ? A.ADDRESS < B.ADDRESS : A.GLOBAL < B.GLOBAL;
  });
  return TABLE;
}

// gcc's "(anonymous namespace)" is "`anonymous namespace'" to msvc, and state rows carry the name
std::string msvc_spelling(const char *NAME) {
  std::string OUT = NAME;
  const std::string FROM = "(anonymous namespace)";
  for (size_t AT = OUT.find(FROM); AT != std::string::npos; AT = OUT.find(FROM, AT)) {
    OUT.replace(AT, FROM.size(), "`anonymous namespace'");
  }
  return OUT;
}

// a c++ name the way the pdb spells it, qualified and without the parameter list
void plain_name(const char *MANGLED, char *NAME, size_t SIZE) {
  int STATUS = -1;
  char *FULL = abi::__cxa_demangle(MANGLED, nullptr, nullptr, &STATUS);
  if (STATUS != 0 || !FULL) {
    std::snprintf(NAME, SIZE, "%s", MANGLED);
    return;
  }
  std::string PLAIN = msvc_spelling(FULL);
  std::free(FULL);
  int DEPTH = 0;
  for (size_t i = 0; i < PLAIN.size(); ++i) {
    if (PLAIN[i] == '<') DEPTH++;
    if (PLAIN[i] == '>') DEPTH--;
    if (PLAIN[i] == '(' && DEPTH == 0) {
      PLAIN.resize(i);
      break;
    }
  }
  std::snprintf(NAME, SIZE, "%s", PLAIN.c_str());
}

}

extern "C" int fepor_symbol_lookup(const void *ADDRESS, char *NAME, size_t SIZE, unsigned long long *OFFSET) {
  LOOKUPS++;
  static const std::vector<Symbol> *TABLE = read_symbols();
  const std::uintptr_t AT = reinterpret_cast<std::uintptr_t>(ADDRESS);
  auto IT = std::upper_bound(TABLE->begin(), TABLE->end(), AT,
                             [](std::uintptr_t VALUE, const Symbol &S) { return VALUE < S.ADDRESS; });
  if (IT == TABLE->begin()) return 0;
  --IT;
  // a symbol with a size ends there, so a heap or library address names nothing
  if (AT - IT->ADDRESS >= std::max<std::uintptr_t>(IT->SIZE, 1)) return 0;
  plain_name(IT->NAME, NAME, SIZE);
  if (OFFSET) *OFFSET = AT - IT->ADDRESS;
  return 1;
}

const char *fepor_type_name(const std::type_info &TYPE) {
  static std::mutex LOCK;
  static std::map<const std::type_info *, std::string> NAMES;
  std::lock_guard<std::mutex> GUARD(LOCK);
  std::string &NAME = NAMES[&TYPE];
  if (NAME.empty()) {
    int STATUS = -1;
    char *PLAIN = abi::__cxa_demangle(TYPE.name(), nullptr, nullptr, &STATUS);
    NAME = STATUS == 0 && PLAIN ? msvc_spelling(PLAIN) : TYPE.name();
    std::free(PLAIN);
  }
  return NAME.c_str();
}

extern "C" size_t fepor_stack_symbols(char (*NAMES)[96], size_t MAX) {
  void *FRAMES[17];
  const int COUNT = backtrace(FRAMES, 17);
  size_t USED = 0;
  for (int i = 1; i < COUNT && USED < MAX; ++i) {
    if (!fepor_symbol_lookup(FRAMES[i], NAMES[USED], 96, nullptr)) std::snprintf(NAMES[USED], 96, "?%p", FRAMES[i]);
    USED++;
  }
  return USED;
}

#endif
