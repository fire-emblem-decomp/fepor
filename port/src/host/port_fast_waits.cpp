// the waits the options shorten beyond fades, see include/game/port_fast_waits.h
#include "m2c/m2c_prelude.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

#include "game/map/map_camera_lock.h"
#include "game/system/game_flags.h"
#include "game/script/event_units_script.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_walk_work.h"
#include "game/port_battle_pace.h"
#include "game/port_clock.h"
#include "game/port_fast_waits.h"
#include "game/port_map_pace.h"
#include "game/proto/map_camera.h"
#include "game/map/map_camera_record.h"
#include "game/proto/proc.h"
#include "port_env.hpp"

// the white backdrop process (SetWhiteBackdrop, fade.c)
PORT_C_BEGIN
extern ProcWord lbl_80293A10[3];
PORT_C_END

namespace {

FeporWaitStats STATS;

bool trace_on() {
  static const bool ON = env_is("FEPOR_WAIT_TRACE");
  return ON;
}

// builtins called since the previous wait, for the trace
std::vector<std::string> SINCE;
// a builtin that starts a sound or an effect with its own length was called since the previous wait. the wait that follows paces
// it, so it stays as long as it was
bool CUE_STARTED = false;

// processes that are alive whatever the script does: the map and its managers, the fades (their length is already cut
// by game.fast_transitions) and the script machinery. a process that is not in this list is something the player watches
// (a unit walking or turning, the title text, a picture sliding in, a sound fading), so an unknown name counts as busy
bool ambient(std::string_view NAME) {
  static const char *const NAMES[] = {
    "AutoProc", "E_BMapBGMCtrl", "E_BMapMain", "E_BMapPlph", "E_BMapVisualize", "E_CtrlInfo", "E_Event", "E_EventCaller",
    "E_EventState", "E_Fade", "E_Flash", "E_ForceFade", "E_MapCloud", "E_MapShader", "E_MapWeather", "E_MapWeatherBridge",
    "E_PreLoad", "E_TerInfo", "E_UnitInfo", "E_WaitF", "E_Wipe", "FaceResMan", "GameController",
    // volume ramps of the music and the ambient sound, nothing to see and they end by themselves
    "E_BGMQuietOn", "E_BGMQuietOf", "E_BGMQuietOff", "E_ENVSilentOn", "E_ENVSilentOff", "E_ENVNoisyOn", "E_ENVNoisyOff",
    // the title text (the timed message) has its fades and hold cut by the same option, in the same ratio as the wait that follows it
    "E_Timei",
    // a status glow on a unit, it stays for as long as the unit has the status
    "E_MuEffectTrust",
  };
  for (const char *N : NAMES) {
    if (NAME == N) return true;
  }
  return false;
}

// EventUnitsScript is E_MuEventInst, the parent the script builtins give the units they move, so a walk, shove or dispos
// process is an event script's when that is above it
bool event_move(const Proc802B0BB8 *PROC) {
  while (reinterpret_cast<uptr>(PROC) >= 8) {
    if (PROC->START == EventUnitsScript) return true;
    PROC = PROC->PARENT;
  }
  return false;
}

// processes of a unit's walk or turn that an event script's sped up moves run through. they don't hold a wait, but one of
// the moving ones alive cuts it no further than the moves are cut
bool moving(const Proc802B0BB8 &PROC, std::string_view NAME) {
  if (NAME == "E_UnitWalk" || NAME == "E_UnitAway") return event_move(&PROC);
  return NAME == "E_MuRotation";
}

// what goes with a move and ends by itself
bool move_extra(std::string_view NAME) {
  static const char *const NAMES[] = { "E_MuEventInst", "E_MuEventWait", "E_MuBlend", "E_MuFoot", "E_MuFlag" };
  for (const char *N : NAMES) {
    if (NAME == N) return true;
  }
  return false;
}

// the cues that a wait paces: music and sound that fade or play on their own, pictures that slide or fade, a quake
bool cue(std::string_view NAME) {
  static const char *const PREFIXES[] = {
    "BGMFadeOut", "BGMFadeIn", "BGMMute", "BGMPlay", "SFXPlay", "RectFade", "RectMove", "RectSetCurve", "GMap", "EventQuake",
    "EffectPlay", "Flash", "TutShow", "Tut3S", "SetWeather",
  };
  for (const char *P : PREFIXES) {
    if (NAME.substr(0, std::strlen(P)) == P) return true;
  }
  return false;
}

// FEPOR_EVENT_TRACE=1 prints the builtins a script calls and, each time it changes, what is alive in a game frame
bool event_trace_on() {
  static const bool ON = env_is("FEPOR_EVENT_TRACE");
  return ON;
}

// tests only: FEPOR_TEST_FT2_OFF=1 leaves waits, holds and moves alone while game.fast_transitions keeps cutting the fades, so a run can
// tell what each of them changes
bool test_off() {
  static const bool OFF = env_is("FEPOR_TEST_FT2_OFF");
  return OFF;
}

int mode() { return test_off() ? FEPOR_TRANSITIONS_OFF : fepor_option_transitions(); }

// tests only: FEPOR_TEST_FT3_OFF=1 leaves the moves and the camera alone
int move_mode() {
  static const bool OFF = env_is("FEPOR_TEST_FT3_OFF");
  return OFF ? FEPOR_TRANSITIONS_OFF : mode();
}

// fast gives a third of the length and instant one tick, never less than one and never to a length under two
s32 shorter(s32 TICKS, int MODE) {
  if (MODE == FEPOR_TRANSITIONS_OFF || TICKS < 2) return TICKS;
  return MODE == FEPOR_TRANSITIONS_INSTANT ? 1 : std::max(1, TICKS / 3);
}

// the camera is catching up with a move a script started (Focus, a map camera angle or an event walk it follows)
bool SCRIPT_CAMERA = false;

// further updates the map camera takes a tick. instant snaps it instead
constexpr int CAMERA_PASSES = 2;

// a camera catch-up only lasts as long as the script that asked for it
bool event_running() {
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
    if (PROC.START && PROC.NAME && std::strcmp(PROC.NAME, "E_Event") == 0) return true;
  }
  return false;
}

int units_moving() {
  int COUNT = 0;
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
    if (PROC.START && PROC.NAME && moving(PROC, PROC.NAME)) ++COUNT;
  }
  return COUNT;
}

// instant jumps a camera move to its end only while no unit is walking. beside a walk it takes fast's rate, as the
// waits do, so a script that waits for the camera still finds the walk as far along as it did
bool snap_camera(int MODE) { return MODE == FEPOR_TRANSITIONS_INSTANT && units_moving() == 0; }

bool camera_settled(const V8028E0F4 *C) {
  return std::fabs(C->TARGET_FOCUS.x - C->FOCUS.x) <= 0.1f && std::fabs(C->TARGET_FOCUS.y - C->FOCUS.y) <= 0.1f &&
    std::fabs(C->TARGET_YAW - C->YAW) <= 1.0f && std::fabs(C->TARGET_PITCH - C->PITCH) <= 1.0f &&
    std::fabs(C->TARGET_DISTANCE - C->DISTANCE) <= 1.0f;
}

}  // namespace

extern "C" int fepor_option_transitions(void) {
  // the bit is set from SuspendEvent to ResumeEvent, which the scripts call around a lesson
  return lbl_803753B0 & EVENT_SUSPENDED ? FEPOR_TRANSITIONS_OFF : fepor_option_int(FEPOR_OPT_GAME_FAST_TRANSITIONS);
}

extern "C" float fepor_walk_step(const Proc802B0BB8 *PROC, u32 FLAGS, float STEP, float END) {
  const int MODE = move_mode();
  if (!event_move(PROC)) {
    ++STATS.WALK_OWN_STEPS;
    // a tile an update while a phase is skipped
    return fepor_pace_skipping() ? END : STEP;
  }
  if (MODE == FEPOR_TRANSITIONS_OFF) return STEP;
  ++STATS.WALK_STEPS;
  // the camera follows the walking unit
  if (FLAGS & 0x40) SCRIPT_CAMERA = true;
  if (MODE == FEPOR_TRANSITIONS_INSTANT) return END;
  // whole ticks, never more than a third of the segment's, so a wait cut to a third does not end before the walk
  const int TICKS = std::max(1, static_cast<int>(END / STEP) / 3);
  return std::max(STEP, (END + 0.5f) / static_cast<float>(TICKS));
}

extern "C" float fepor_walk_anim(const Proc802B0BB8 *PROC, float SPEED) {
  if (move_mode() == FEPOR_TRANSITIONS_OFF || !event_move(PROC)) return SPEED;
  return std::max(SPEED, 3.0f);
}

extern "C" s32 fepor_walk_ticks(const Proc802B0BB8 *PROC, s32 TICKS) {
  if (!event_move(PROC)) return fepor_pace_skipping() ? 1 : TICKS;
  return fepor_script_ticks(TICKS);
}

extern "C" s32 fepor_script_ticks(s32 TICKS) {
  const int MODE = move_mode();
  if (MODE == FEPOR_TRANSITIONS_OFF || TICKS < 2) return TICKS;
  ++STATS.TURNS;
  return shorter(TICKS, MODE);
}

extern "C" s32 fepor_motion_extra(const Proc802B0BB8 *PROC) {
  const int MODE = move_mode();
  if (MODE == FEPOR_TRANSITIONS_OFF || !event_move(PROC)) return 0;
  ++STATS.SHOVE_TICKS;
  return MODE == FEPOR_TRANSITIONS_INSTANT ? 0x1000 : 2;
}

extern "C" s32 fepor_event_camera_extra(void) {
  const int MODE = move_mode();
  if (MODE == FEPOR_TRANSITIONS_OFF) return 0;
  ++STATS.EVENT_CAMERA_TICKS;
  return snap_camera(MODE) ? 0x100000 : 2;
}

extern "C" void fepor_camera_catch_up(void) {
  // nobody sees the map camera travel in a skipped phase
  if (fepor_pace_skipping()) {
    if (MapCameraGet()) MapCameraJumpAndTurn();
    return;
  }
  const int MODE = move_mode();
  if (!SCRIPT_CAMERA) return;
  V8028E0F4 *C = MapCameraGet();
  // a move the script did not wait for keeps its own speed once the script is over
  if (MODE == FEPOR_TRANSITIONS_OFF || !C || camera_settled(C) || !event_running()) {
    SCRIPT_CAMERA = false;
    return;
  }
  if (snap_camera(MODE)) {
    ++STATS.CAMERA_PASSES;
    MapCameraJumpAndTurn();
    return;
  }
  // the camera's own update again, with its buttons off (a non zero count does that)
  ++lbl_80375460;
  for (int i = 0; i < CAMERA_PASSES; ++i) {
    ++STATS.CAMERA_PASSES;
    C->v3();
  }
  --lbl_80375460;
}

extern "C" void fepor_wait_note_builtin(const char *NAME) {
  if (mode() != FEPOR_TRANSITIONS_OFF && cue(NAME)) CUE_STARTED = true;
  // the builtins that move the map camera and leave it to follow
  if (move_mode() != FEPOR_TRANSITIONS_OFF && (std::strcmp(NAME, "Focus") == 0 || std::strcmp(NAME, "UnitFocus") == 0 ||
      std::strcmp(NAME, "SetMapCamera") == 0 || std::strcmp(NAME, "PastMapCamera") == 0)) SCRIPT_CAMERA = true;
  if (trace_on() && SINCE.size() < 64) SINCE.emplace_back(NAME);
  // how many units are walking or turning when the script makes the call, which the order check of the suite reads
  if (event_trace_on()) std::printf("fepor: evt call %llu %s moving=%d\n", static_cast<unsigned long long>(fepor_tick_count()), NAME, units_moving());
}

extern "C" void fepor_event_trace_frame(void) {
  if (!event_trace_on()) return;
  static std::string LAST;
  std::string LINE = "live=";
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
    if (!PROC.START) continue;
    LINE += PROC.NAME && PROC.NAME[0] ? PROC.NAME : "(anonymous)";
    LINE += ',';
  }
  int CAMERA = 0;
  if (const V8028E0F4 *C = MapCameraGet()) {
    if (std::fabs(C->TARGET_FOCUS.x - C->FOCUS.x) > 0.1f || std::fabs(C->TARGET_FOCUS.y - C->FOCUS.y) > 0.1f) CAMERA |= 1;
    if (std::fabs(C->TARGET_YAW - C->YAW) > 1.0f || std::fabs(C->TARGET_PITCH - C->PITCH) > 1.0f ||
        std::fabs(C->TARGET_DISTANCE - C->DISTANCE) > 1.0f) CAMERA |= 2;
  }
  LINE += " cam=" + std::to_string(CAMERA) + " ec=" + std::to_string(static_cast<int>(EventCameraMoves()));
  if (LINE == LAST) return;
  LAST = LINE;
  std::printf("fepor: evt at %llu %s\n", static_cast<unsigned long long>(fepor_tick_count()), LINE.c_str());
}

extern "C" void fepor_skip_logos(Proc802B0BB8 *PROC, ProcWord *SCRIPT, int WORD) {
  if (!fepor_option_int(FEPOR_OPT_GAME_SKIP_INTRO)) return;
  PROC->PC = &SCRIPT[WORD];
  ++STATS.LOGOS_SKIPPED;
}

extern "C" s32 fepor_event_wait(s32 FRAMES, s32 MS) {
  const int MODE = mode();
  const bool SCALED = move_mode() != FEPOR_TRANSITIONS_OFF;
  bool BUSY_PROC = false;
  bool BUSY_CAMERA = false;
  bool MOVING = false;
  // instant also cuts a wait that shows nothing but the white backdrop, such as the one before the first chapter card,
  // once nothing is preloading
  bool BACKDROP = false;
  bool LOADING = false;
  std::string LIVE_NAMES;
  if (MODE != FEPOR_TRANSITIONS_OFF || trace_on()) {
    for (unsigned int i = 0; i < 256; ++i) {
      const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
      if (!PROC.START) continue;
      const std::string_view NAME = PROC.NAME && PROC.NAME[0] ? PROC.NAME : "(anonymous)";
      if (trace_on()) LIVE_NAMES += std::string(NAME) + ",";
      LOADING = LOADING || NAME == "E_PreLoad";
      // the event camera process lives from its creation to its deletion, it moves only until its work is finished
      if (NAME == "E_EC") {
        const bool UNFINISHED = EventCameraMoves() != 0;
        if (SCALED) MOVING = MOVING || UNFINISHED;
        else BUSY_CAMERA = BUSY_CAMERA || UNFINISHED;
      } else if (SCALED && moving(PROC, NAME)) {
        MOVING = true;
      } else if (!ambient(NAME) && !(SCALED && move_extra(NAME))) {
        // FEPOR_TEST_WA1_OFF=1 (tests only) leaves this wait at its length, to compare against
        if (MODE == 2 && PROC.START == lbl_80293A10 && !std::getenv("FEPOR_TEST_WA1_OFF")) BACKDROP = true;
        else BUSY_PROC = true;
      }
    }
  }
  s32 GIVEN = FRAMES;
  if (MODE != FEPOR_TRANSITIONS_OFF && FRAMES > 1) {
    ++STATS.WAITS;
    if (BUSY_PROC || (BACKDROP && LOADING)) {
      ++STATS.WAITS_BUSY_PROC;
    } else if (BUSY_CAMERA) {
      ++STATS.WAITS_BUSY_CAMERA;
    } else if (CUE_STARTED) {
      ++STATS.WAITS_BUSY_CUE;
    } else {
      // beside a move the wait is cut as far as the move is, in instant too
      if (MOVING) ++STATS.WAITS_BESIDE_MOVE;
      GIVEN = shorter(FRAMES, MOVING ? 1 : MODE);
      ++STATS.WAITS_SHORTENED;
      STATS.WAITS_ASKED += static_cast<unsigned long long>(FRAMES);
      STATS.WAITS_GIVEN += static_cast<unsigned long long>(GIVEN);
    }
  }
  if (GIVEN != FRAMES) std::printf("fepor: ft2 wait asked=%d given=%d\n", static_cast<int>(FRAMES), static_cast<int>(GIVEN));
  if (trace_on()) {
    std::string LINE = "fepor: wait frames=" + std::to_string(FRAMES) + " ms=" + std::to_string(MS) + " given=" + std::to_string(GIVEN) +
      " cue=" + std::to_string(CUE_STARTED ? 1 : 0) + " since=";
    for (const auto &N : SINCE) LINE += N + ",";
    LINE += " live=" + LIVE_NAMES;
    std::printf("%s\n", LINE.c_str());
  }
  SINCE.clear();
  CUE_STARTED = false;
  return GIVEN;
}

extern "C" s16 fepor_proc_wait(const Proc802B0BB8 *PROC, s32 TICKS) {
  const long WORD = static_cast<long>(PROC->PC - PROC->START) - 1;
  const char *NAME = PROC->NAME ? PROC->NAME : "(anonymous)";
  s32 GIVEN = TICKS;
  // the phase banner's two short holds (2 and 10 ticks) follow its slide, and its lengths are cut with the fades
  // the experience window's 10 ticks before the bar runs
  if ((std::strcmp(NAME, "E_PhaseChange") == 0 || std::strcmp(NAME, "E_ExpWindow") == 0) && mode() != FEPOR_TRANSITIONS_OFF) {
    GIVEN = shorter(TICKS, mode());
    if (GIVEN != TICKS) {
      ++STATS.PROC_WAITS_SHORTENED;
      std::printf("fepor: ft2 procwait %s asked=%d given=%d\n", NAME, static_cast<int>(TICKS), static_cast<int>(GIVEN));
    }
  }
  if (trace_on()) {
    std::printf("fepor: procwait %s word=%ld ticks=%d given=%d at=%llu\n", NAME, WORD, static_cast<int>(TICKS), static_cast<int>(GIVEN),
      static_cast<unsigned long long>(fepor_tick_count()));
  }
  return static_cast<s16>(GIVEN);
}

extern "C" float fepor_hold_ticks(float TICKS) {
  const int MODE = mode();
  if (MODE == FEPOR_TRANSITIONS_OFF || TICKS < 2.0f) return TICKS;
  // a held A and the skip of a battle leave the full experience bar up long enough to read it
  if (const int SHOWN = fepor_pace_bar_ticks()) return std::min(TICKS, static_cast<float>(SHOWN));
  if (fepor_battle_cut()) return static_cast<float>(fepor_battle_bar_ticks(static_cast<s32>(TICKS)));
  const float GIVEN = static_cast<float>(shorter(static_cast<s32>(TICKS), MODE));
  ++STATS.HOLDS;
  STATS.HOLDS_ASKED += static_cast<unsigned long long>(TICKS);
  STATS.HOLDS_GIVEN += static_cast<unsigned long long>(GIVEN);
  return GIVEN;
}

// the battle scene
extern "C" s32 fepor_battle_ticks(s32 TICKS) {
  const int MODE = mode();
  if (MODE == FEPOR_TRANSITIONS_OFF || TICKS < 2) return TICKS;
  const s32 GIVEN = shorter(TICKS, MODE);
  ++STATS.BATTLE_WAITS;
  STATS.BATTLE_ASKED += static_cast<unsigned long long>(TICKS);
  STATS.BATTLE_GIVEN += static_cast<unsigned long long>(GIVEN);
  return GIVEN;
}

extern "C" s32 fepor_battle_start_ticks(s32 TICKS) {
  // the scene's camera takes three ticks to take its place, a motion that starts before would lose its own camera to it
  constexpr s32 CAMERA_TICKS = 5;
  if (mode() != FEPOR_TRANSITIONS_INSTANT) return fepor_battle_ticks(TICKS);
  ++STATS.BATTLE_WAITS;
  STATS.BATTLE_ASKED += static_cast<unsigned long long>(TICKS);
  STATS.BATTLE_GIVEN += static_cast<unsigned long long>(CAMERA_TICKS);
  return std::min(TICKS, CAMERA_TICKS);
}

extern "C" s32 fepor_battle_step(s32 STEP, s32 END) {
  const int MODE = mode();
  if (MODE == FEPOR_TRANSITIONS_OFF) return STEP;
  return MODE == FEPOR_TRANSITIONS_INSTANT ? std::max(STEP, END) : STEP * 3;
}

extern "C" s32 fepor_battle_shade(s32 ALPHA, s32 STEP, s32 END) {
  return mode() == 0 ? ALPHA : std::min(ALPHA + fepor_battle_step(STEP, END), END);
}

extern "C" s32 fepor_exp_count(s32 COUNTER, s32 END) {
  if (mode() == 0) return COUNTER;
  return std::min(COUNTER - 1 + fepor_battle_step(1, END), END);
}

extern "C" void fepor_wait_stats(FeporWaitStats *OUT) { *OUT = STATS; }
