// which functions a run entered (FEPOR_COVERAGE=<file>), for tools/port_coverage.py. windows marks them in port_coverage.asm
#if defined(_MSC_VER) && defined(_M_X64)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iterator>
#include <map>
#include <string>

extern "C" {
unsigned char FEPOR_COVERAGE_ACTIVE;
unsigned char FEPOR_COVERAGE_BITS[0x1000000];
extern IMAGE_DOS_HEADER __ImageBase;
}

namespace {
class CoverageSession {
  const DWORD64 BASE = reinterpret_cast<DWORD64>(&__ImageBase);
  std::filesystem::path OUTPUT;
  std::filesystem::path MODULE;

public:
  CoverageSession() {
    const char *OUTPUT_PATH = std::getenv("FEPOR_COVERAGE");
    if (!OUTPUT_PATH || !*OUTPUT_PATH) return;
    auto NT = reinterpret_cast<const IMAGE_NT_HEADERS64 *>(BASE + __ImageBase.e_lfanew);
    if (NT->Signature != IMAGE_NT_SIGNATURE) return;
    const IMAGE_SECTION_HEADER *SECTION = IMAGE_FIRST_SECTION(NT);
    for (size_t i = 0; i < NT->FileHeader.NumberOfSections; ++i) {
      if ((SECTION[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) &&
          SIZE_T(SECTION[i].VirtualAddress) + SECTION[i].Misc.VirtualSize >= sizeof(FEPOR_COVERAGE_BITS)) {
        std::fputs("fepor: coverage text exceeds address bitmap\n", stderr);
        return;
      }
    }

    wchar_t EXE_PATH[32768];
    const DWORD LENGTH = GetModuleFileNameW(nullptr, EXE_PATH, static_cast<DWORD>(std::size(EXE_PATH)));
    if (!LENGTH || LENGTH == std::size(EXE_PATH)) {
      std::fputs("fepor: could not find the executable for coverage\n", stderr);
      return;
    }
    OUTPUT = std::filesystem::u8path(OUTPUT_PATH);
    MODULE = EXE_PATH;
    FEPOR_COVERAGE_ACTIVE = 1;
  }

  ~CoverageSession() {
    if (!FEPOR_COVERAGE_ACTIVE) return;
    FEPOR_COVERAGE_ACTIVE = 0;
    HANDLE PROCESS;
    if (!DuplicateHandle(GetCurrentProcess(), GetCurrentProcess(), GetCurrentProcess(), &PROCESS, 0,
                         FALSE, DUPLICATE_SAME_ACCESS)) {
      std::fputs("fepor: could not open process symbols for coverage\n", stderr);
      return;
    }
    if (!SymInitializeW(PROCESS, MODULE.parent_path().c_str(), FALSE)) {
      CloseHandle(PROCESS);
      std::fputs("fepor: could not initialize process symbols for coverage\n", stderr);
      return;
    }
    SymLoadModuleExW(PROCESS, nullptr, MODULE.c_str(), nullptr, BASE, 0, nullptr, 0);

    alignas(SYMBOL_INFO) unsigned char STORAGE[sizeof(SYMBOL_INFO) + MAX_SYM_NAME]{};
    auto *SYMBOL = reinterpret_cast<SYMBOL_INFO *>(STORAGE);
    SYMBOL->SizeOfStruct = sizeof(*SYMBOL);
    SYMBOL->MaxNameLen = MAX_SYM_NAME;
    std::map<DWORD64, std::string> ROWS;
    for (size_t i = 1; i < sizeof(FEPOR_COVERAGE_BITS); ++i) {
      if (!FEPOR_COVERAGE_BITS[i]) continue;
      DWORD64 DISPLACEMENT;
      if (SymFromAddr(PROCESS, BASE + i - 1, &DISPLACEMENT, SYMBOL))
        ROWS.emplace(SYMBOL->Address - BASE, SYMBOL->Name);
      else
        ROWS.emplace(i - 1, "(unknown)");
    }
    SymCleanup(PROCESS);
    CloseHandle(PROCESS);

    std::ofstream REPORT(OUTPUT, std::ios::binary | std::ios::trunc);
    REPORT << "rva\tsymbol\n";
    for (const auto &ROW : ROWS)
      REPORT << std::hex << ROW.first << '\t' << ROW.second << '\n';
    REPORT.flush();
    if (!REPORT || ROWS.empty()) std::fputs("fepor: incomplete game-function coverage\n", stderr);
  }
};

CoverageSession COVERAGE;
}
#endif

// the linux sanitizer build calls this at every function entry (-finstrument-functions), so its test runs also tell which
// functions they reached. FEPOR_COVERAGE names the file, "symbol" per line
#if defined(__linux__) && defined(FEPOR_SANITIZE)
#include "m2c/m2c_prelude.h"
#include "game/script/vm_record.h"
#include "game/script/event_vm_threads.h"
#include "game/port_platform.h"
#include "game/port_vm_cover.h"
#include "game/script/vm_opcodes.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

extern "C" const char __executable_start[];
extern "C" const char etext[];

namespace {
// one byte per 16 of program text, functions start on that boundary
unsigned char ENTERED[1 << 23];
bool ACTIVE;
// one flag per byte of each script, by the script's name
std::map<std::string, std::vector<bool>> SCRIPTS;
std::map<std::pair<std::string, size_t>, u8> BRANCHES;
int REACHED_COUNT;
bool FLIPS;
// for every script function the game calls: how many words were on the thread's stack before it (LEFT) and the most there were
struct StackUse { long LEFT = 0; long MOST = 0; };
std::map<std::string, StackUse> STACKS;
std::map<const VmThread *, StackUse *> CALLED_BY_GAME;

class CoverageSession {
  std::string OUTPUT;

public:
  CoverageSession() {
    const char *PATH = std::getenv("FEPOR_COVERAGE");
    if (!PATH || !*PATH) return;
    OUTPUT = PATH;
    ACTIVE = true;
  }

  ~CoverageSession() {
    if (!ACTIVE) return;
    ACTIVE = false;
    std::set<std::string> NAMES;
    for (size_t i = 0; i < sizeof(ENTERED); ++i) {
      if (!ENTERED[i]) continue;
      char NAME[512];
      unsigned long long OFFSET;
      if (fepor_symbol_lookup(__executable_start + i * 16, NAME, sizeof(NAME), &OFFSET)) NAMES.insert(NAME);
    }
    std::FILE *REPORT = std::fopen(OUTPUT.c_str(), "w");
    if (!REPORT) return;
    for (const std::string &NAME : NAMES) std::fprintf(REPORT, "%s\n", NAME.c_str());
    // "vm:<script>", then the offsets of the instructions
    for (const auto &[NAME, REACHED] : SCRIPTS) {
      std::fprintf(REPORT, "vm:%s\t", NAME.c_str());
      for (size_t i = 0; i < REACHED.size(); ++i)
        if (REACHED[i]) std::fprintf(REPORT, "%zx ", i);
      std::fputc('\n', REPORT);
    }
    // "stack:<thread>:<script>:<function>", then the words before it and the most
    for (const auto &[NAME, USE] : STACKS) std::fprintf(REPORT, "stack:%s\t%ld\t%ld\n", NAME.c_str(), USE.LEFT, USE.MOST);
    std::fclose(REPORT);
  }
};

CoverageSession COVERAGE;
}

extern "C" void port_vm_flip_branches(int ON) { FLIPS = ON != 0; }
extern "C" int port_vm_reached(void) { return REACHED_COUNT; }

extern "C" void port_vm_cover(VmThread *THREAD) {
  const VmMod *SCRIPT = PORT_PTR(VmMod, THREAD->func->mod);
  if (!SCRIPT) return;
  std::vector<bool> &REACHED = SCRIPTS[SCRIPT->name];
  const size_t OFFSET = THREAD->pc - reinterpret_cast<const u8 *>(SCRIPT);
  if (OFFSET >= 0x100000) return;
  static bool IN_CALL;
  static std::map<const VmThread *, const s32 *> FRAMES;
  const VmFunc *const FUNCTION = THREAD->func;
  // a loop back to the first instruction keeps its frame
  const bool SAME_FRAME = FRAMES[THREAD] == THREAD->LOCALS;
  FRAMES[THREAD] = THREAD->LOCALS;
  if (!IN_CALL && !SAME_FRAME && THREAD->pc == PORT_GADDR(const u8 *, FUNCTION->code)) {
    const char *const CALLED = FUNCTION->name ? PORT_GADDR(const char *, FUNCTION->name) : "";
    StackUse &USE = STACKS[std::string(THREAD == &lbl_8032A040 ? "map" : THREAD == &lbl_8032A060 ? "lesson" : "lesson map") + ":" + SCRIPT->name + ":" + std::to_string(FUNCTION->INDEX) + CALLED];
    USE.LEFT = std::max<long>(USE.LEFT, THREAD->LOCALS - THREAD->base);
    CALLED_BY_GAME[THREAD] = &USE;
  }
  if (StackUse *USE = CALLED_BY_GAME[THREAD]) USE->MOST = std::max<long>(USE->MOST, THREAD->sp - THREAD->base);
  IN_CALL = *THREAD->pc == VM_CALL || *THREAD->pc == VM_CALL_BY_NAME;
  if (OFFSET >= REACHED.size()) REACHED.resize(OFFSET + 1);
  if (!REACHED[OFFSET]) REACHED_COUNT++;
  REACHED[OFFSET] = true;
  // what the last script call asked, and how many instructions ago. only an answer that a player's game can have either way is changed: a flag,
  // or whether somebody lives. the difficulty, a check whether an event exists and the like stay
  static u32 ASKED, AGE;
  AGE++;
  if (*THREAD->pc == VM_CALL_BY_NAME) {
    const char *const NAME = PORT_GADDR(const char *, SCRIPT->STRINGS + (THREAD->pc[1] << 8 | THREAD->pc[2]));
    static const char *const VARY[] = {"get", "UnitCheckLiveByPID", "UnitCheckExistsByPID", "UnitCheckDeadHereByPID"};
    for (const char *VARIES : VARY) {
      if (std::strcmp(NAME, VARIES) != 0) continue;
      // the same question, by its text, gets the same change for the whole run
      ASKED = 2166136261u;
      for (const char *AT : {NAME, PORT_VMP(const char *, THREAD->sp[-1])})
        for (; *AT; ++AT) ASKED = (ASKED ^ static_cast<u8>(*AT)) * 16777619u;
      AGE = 0;
    }
  }
  if (*THREAD->pc < VM_JUMP_IF || *THREAD->pc > VM_JUMP_IF_NOT_KEEP) return;
  // FEPOR_TEST_BRANCHES=<seed>: a quarter of these questions of the chapter scripts get the other answer
  static const char *const SEED = std::getenv("FEPOR_TEST_BRANCHES");
  if (SEED && SCRIPT->name[0] == 'C') {
    if (AGE <= 2 && ((ASKED ^ static_cast<u32>(std::atoi(SEED)) * 2654435761u) * 1664525u) >> 30 == 0) THREAD->sp[-1] = THREAD->sp[-1] == 0;
    return;
  }
  if (!FLIPS) return;
  // bit 0 and 1: gone with a false and with a true condition
  u8 &WENT = BRANCHES[{SCRIPT->name, OFFSET}];
  s32 &CONDITION = THREAD->sp[-1];
  if (WENT == (CONDITION ? 2 : 1)) CONDITION = CONDITION == 0;
  WENT |= CONDITION ? 2 : 1;
}

extern "C" void __cyg_profile_func_enter(void *FUNCTION, void *) {
  if (!ACTIVE) return;
  const size_t INDEX = static_cast<size_t>(static_cast<const char *>(FUNCTION) - __executable_start) / 16;
  if (INDEX < sizeof(ENTERED)) ENTERED[INDEX] = 1;
}

extern "C" void __cyg_profile_func_exit(void *, void *) {}
#endif
