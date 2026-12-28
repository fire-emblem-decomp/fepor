// what the test runs print about random numbers and script calls, to find where two runs part: FEPOR_RNG_CALLS=1 the draws of
// chapter 1's opening, FEPOR_RNG_CALLERS=1 every draw with the function that asked for it, FEPOR_VM_TRACE=1 every script builtin
#include "port_env.hpp"
#include "port_rng_caller.hpp"
#include "port_state.hpp"

#include "game/system/rnd_seeds.h"
#include "game/event/face_mouth_work.h"
#include "game/gfx/display_flags.h"
#include "game/port_fast_waits.h"
#include "game/port_rng_trace.h"
#include "game/port_runtime.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/script/vm_record.h"

#include <cstdio>
#include <cstring>
#include <iterator>
#include <map>

namespace {

bool TRACE_RNG;
bool TRACE_OPENING;
bool TRACE_CALLERS;
// the run starts from a chapter save
bool CHAPTER_SAVE;
unsigned int CALLER_STEPS;
std::map<std::string, unsigned int> CALLER_COUNTS;
#ifdef FEPOR_RUNTIME
bool SPEECH_SEEN;
#endif
unsigned int OPENING_POLLS;
std::map<u32, unsigned int> RNG_CALLS;

}  // namespace

namespace fepor_state {

void trace_init(bool FROM_SAVE) {
  CHAPTER_SAVE = FROM_SAVE;
  TRACE_RNG = env_is("FEPOR_RNG_CALLS");
  // the counts name the stack through the pdb, which is slow
  TRACE_CALLERS = env_is("FEPOR_RNG_CALLERS");
}

void trace_milestone(const std::string &NAME, std::string_view LOG) {
  if (TRACE_CALLERS) {
    for (const auto &CALL : CALLER_COUNTS) std::printf("rng caller %s %s count=%u\n", NAME.c_str(), CALL.first.c_str(), CALL.second);
  }
  if (TRACE_RNG && NAME == "chapter_1_opening") {
    TRACE_OPENING = true;
    std::printf("rng opening video_flags=%08x\n", unsigned(lbl_80376554));
  }
  if (TRACE_OPENING && LOG == "fepor: player phase 1") {
    for (const auto &CALL : RNG_CALLS) {
      std::printf("rng call 8000d00c/%08x count=%u\n", CALL.first, CALL.second);
    }
    std::printf("rng window polls=%u\n", OPENING_POLLS);
    TRACE_OPENING = false;
  }
}

}  // namespace fepor_state

#ifdef FEPOR_RUNTIME
PORT_C_ENTRY void fepor_opening_speech_seen(void) {
  // the first speaking portrait anchors the input of chapter 1's opening and of a chapter save replay (FEPOR_STATE_MAP)
  if ((TRACE_OPENING || CHAPTER_SAVE) && !SPEECH_SEEN) {
    SPEECH_SEEN = true;
    fepor_input_anchor_next_poll("fepor: opening portrait speaking");
  }
}
#endif

extern "C" size_t fepor_stack_symbols(char (*NAMES)[96], size_t MAX);

// the name of a function as the symbols have it. it only compiles while the function is called that
#define NAME_OF(FUNCTION) (static_cast<void>(&(FUNCTION)), #FUNCTION)

std::string rng_caller() {
  char NAMES[9][96];
  const size_t COUNT = fepor_stack_symbols(NAMES, std::size(NAMES));
  for (size_t i = 0; i < COUNT; ++i) {
    const std::string_view NAME = NAMES[i];
    // the generator's own functions and the port's hooks around them. this function's frame may have a name or not
    if (NAME.substr(0, 6) == "fepor_" || NAME.substr(0, 10) == "rng_caller" || NAME == NAME_OF(GetRnd) || NAME == NAME_OF(RollPercent) ||
        NAME == NAME_OF(RollAverage)) continue;
    return NAMES[i];
  }
  return "unknown";
}
#undef NAME_OF

// counts each draw by the game function that asked for it
PORT_C_ENTRY void fepor_rng_called(u32 NATIVE_FUNCTION) {
  if (!TRACE_CALLERS) return;
  char KEY[128];
  std::snprintf(KEY, sizeof(KEY), "%08x/%s", unsigned(NATIVE_FUNCTION), rng_caller().c_str());
  ++CALLER_COUNTS[KEY];
  std::printf("rng seq %u %s\n", ++CALLER_STEPS, KEY);
}

// one line per script builtin call: name, arguments (a string address as the text, another address as ptr) and result
PORT_C_ENTRY void fepor_vm_trace(const VmBuiltin *BUILTIN, const s32 *ARGS, s32 RESULT) {
  fepor_wait_note_builtin(port_vm_name(BUILTIN->name));
  static const bool ON = env_is("FEPOR_VM_TRACE");
  if (!ON) return;
  std::string LINE = "vm ";
  LINE += port_vm_name(BUILTIN->name);
  for (int i = 0; i < BUILTIN->argc; ++i) {
    const u32 W = static_cast<u32>(ARGS[i]);
    LINE += ' ';
    // a script word that holds a game address is an offset into mem1 on the host, as in 0x8xxxxxxx on the console
    if (W >= 0x10000u && W < 0x1800000u) {
      const char *S = static_cast<const char *>(port_ptr32(W));
      size_t N = 0;
      while (N < 48 && ((static_cast<unsigned char>(S[N]) >= 32 && S[N] < 127) || static_cast<unsigned char>(S[N]) >= 128)) ++N;
      if (N >= 1 && N < 48 && S[N] == '\0') {
        LINE += '"';
        for (size_t K = 0; K < N; ++K) {
          const unsigned char C = static_cast<unsigned char>(S[K]);
          if (C >= 128 || C == '%') {
            char HEX[4];
            std::snprintf(HEX, sizeof(HEX), "%%%02X", unsigned(C));
            LINE += HEX;
          } else {
            LINE += static_cast<char>(C);
          }
        }
        LINE += '"';
      } else {
        LINE += "ptr";
      }
    } else {
      LINE += std::to_string(ARGS[i]);
    }
  }
  LINE += " = " + std::to_string(RESULT);
  std::printf("%s\n", LINE.c_str());
  fepor_ledger_line(LINE.c_str());
}

PORT_C_ENTRY void fepor_rng_input_poll(void) {
  if (TRACE_OPENING) ++OPENING_POLLS;
}

PORT_C_ENTRY s32 fepor_rng_range_at(s32 LIMIT, u32 NATIVE_RETURN_PC) {
  if (TRACE_OPENING) {
    ++RNG_CALLS[NATIVE_RETURN_PC];
    std::printf("rng step 8000d00c/%08x poll=%u state=%u,%u,%u\n",
                NATIVE_RETURN_PC, OPENING_POLLS,
                unsigned(lbl_803753F0[0]), unsigned(lbl_803753F0[1]),
                unsigned(lbl_803753F0[2]));
  }
  return GetRnd(LIMIT);
}

PORT_C_ENTRY s32 fepor_rng_mouth_at(s32 LIMIT, u32 NATIVE_RETURN_PC, const FaceMouthProc *MOUTH) {
  if (TRACE_OPENING) {
    const FaceWork &FACE = MOUTH->W.FACE->W;
    std::printf("rng mouth slot=%u frame=%d flags=%04x\n", unsigned(FACE.SLOT),
                int(MOUTH->W.FRAME), unsigned(FACE.FLAGS));
  }
  // a talking face draws by the frame, so two runs that differ in how long a scene takes end with other random numbers.
  // FEPOR_TEST_QUIET_MOUTH=1 (tests only) leaves the game's stream alone here, so their rows can be compared whole
  static const bool QUIET = env_is("FEPOR_TEST_QUIET_MOUTH");
  if (QUIET) return LIMIT / 2;
  return fepor_rng_range_at(LIMIT, NATIVE_RETURN_PC);
}
