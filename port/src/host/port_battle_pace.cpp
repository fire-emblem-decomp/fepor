// the speed of the battle scene, see include/game/port_battle_pace.h
#include "m2c/m2c_prelude.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <iterator>

#include "game/gfx/frame_wait_any_key_work.h"
#include "game/system/proc_record.h"
#include "game/port_clock.h"
#include "game/port_battle_pace.h"
#include "game/port_hold_a.h"
#include "game/port_options.h"
#include "game/port_update_pace.h"
#include "game/proto/proc.h"
#include "game/battle/battle_scene_record.h"

extern "C" {
extern struct MenuMgr80375B28 *lbl_80375B28;
extern u8 PREVIEW_IS_OPEN;
}

namespace {

FeporBattlePaceStats STATS;

// game.hold_a_speed: 0.3 s for any press, counted from the press itself, also when that was on the map. the one that confirmed the attack is about
// half a second old when the scene appears, so it is long up again unless the player means it
constexpr int HOLD_PICTURES = 15;
FeporHoldA HOLD;
bool HELD;

// updates in halves a scene has while A is held
int RATE;

// pictures the experience bar stands at its end before a held A closes its window
constexpr int BAR_PICTURES = 17;
int BAR_SHOWN;

// updates of a wait that a held A cuts. a run on the tick clock has no real time to fill, so it takes a fixed number a picture
constexpr int TICKED_UPDATES = 40;
constexpr auto WAIT_TIME = std::chrono::milliseconds(10);
std::chrono::steady_clock::time_point WAIT_FROM;
// the picture on screen follows such updates
bool CUT_LAST;
// they run now
bool CUTTING;
// the state of the scene and its timer after the update before
int OLD_STATE;
int OLD_TIMER;
// sounds that began in this picture's cut updates. a bar that fills in one picture makes its click once
char STARTED[8][64];
int STARTED_COUNT;

// what the processes say
struct Procs {
  // what the player reads or answers, at its own speed: boss and death quotes, tutorials, the level up panel, prompts
  bool READING = false;
  // the way into a scene, the scene and the way back
  bool SCENE = false;
  // a battle on the map, and one of its timed pauses
  bool MAP = false;
  bool PAUSE = false;
  // the experience window, and the wait after its bar is full
  bool EXP = false;
  bool FULL = false;
};

Procs look() {
  static const char *const READ[] = {"E_Event", "E_Talk", "E_TalkWindow", "E_TutEvent", "E_TI", "E_LevelUp", "E_Menu", "E_Popup", "E_GameOver"};
  Procs P;
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
    if (!PROC.START || !PROC.NAME || PROC.NAME[0] != 'E') continue;
    const auto is = [&PROC](const char *NAME) { return std::strcmp(PROC.NAME, NAME) == 0; };
    if (is("E_KiriEnt")) P.SCENE = true;
    else if (is("E_OnBtSeq")) {
      P.MAP = true;
      P.PAUSE = P.PAUSE || PROC.TIMER > 0;
    } else if (is("E_ExpWindow")) P.EXP = true;
    else if (is("E_FrameWaitAnyKey")) {
      const Proc802B0BB8 *PARENT = PROC.PARENT;
      if (reinterpret_cast<uptr>(PARENT) < 8 || !PARENT->NAME) continue;
      if (std::strcmp(PARENT->NAME, "E_ExpWindow") == 0) P.FULL = true;
      if (std::strcmp(PARENT->NAME, "E_OnBtSeq") == 0) P.PAUSE = true;
    } else {
      for (const char *N : READ) P.READING = P.READING || is(N);
    }
  }
  return P;
}

const BattleScene800CB1F4 *scene() { return reinterpret_cast<const BattleScene800CB1F4 *>(lbl_80375B28); }

// the scene is up and is not the preview of the help menu, which sets PREVIEW_IS_OPEN
bool playing() { return scene() && !scene()->FINISHED && !PREVIEW_IS_OPEN; }

// the steps of BattleSceneRunState in which both units only stand: the start, between two blows, and from the end of the fight to the fade
bool standing(int STATE, int TIMER) {
  // the attacker is back and its timer runs
  if (STATE == 0x1C) return OLD_STATE == 0x1C && TIMER < OLD_TIMER;
  return (STATE >= 0 && STATE <= 5) || STATE >= 0x2C;
}

// nothing moves that the player could want to see
bool waiting(const Procs &P) {
  if (P.EXP) {
    if (!P.FULL) {
      BAR_SHOWN = 0;
      return true;
    }
    return BAR_SHOWN >= BAR_PICTURES;
  }
  if (playing()) return standing(scene()->state, scene()->timer);
  return !P.SCENE && P.MAP && P.PAUSE;
}

bool time_left(int DONE) {
  if (DONE == 0) WAIT_FROM = std::chrono::steady_clock::now();
  if (fepor_speed_enabled()) return DONE < TICKED_UPDATES;
  return std::chrono::steady_clock::now() - WAIT_FROM < WAIT_TIME;
}

int speed() { return fepor_pace_of_choice(fepor_option_int(FEPOR_OPT_GAME_BATTLE_SPEED)); }

}  // namespace

extern "C" int fepor_pace_hold_updates(int DONE) {
  if (DONE == 0) {
    HELD = fepor_hold_a(&HOLD, 1, HOLD_PICTURES, HOLD_PICTURES);
    CUT_LAST = CUTTING = false;
    RATE = 0;
    STARTED_COUNT = 0;
    ++BAR_SHOWN;
  }
  const Procs P = look();
  const bool WAITS = waiting(P);
  OLD_STATE = playing() ? scene()->state : -1;
  OLD_TIMER = playing() ? scene()->timer : 0;
  CUTTING = false;
  fepor_option_cut_fades(fepor_battle_cut);
  // a panel or a dialogue takes A itself and keeps its pace
  if (!HELD || P.READING || PREVIEW_IS_OPEN) return FEPOR_PACE_PASS;
  if (P.SCENE) RATE = fepor_hold_a_rate(speed());
  if (WAITS && time_left(DONE)) {
    CUT_LAST = CUTTING = true;
    ++STATS.CUT;
    return FEPOR_PACE_ANOTHER;
  }
  // a battle on the map has the map's own rate
  return playing() ? RATE : FEPOR_PACE_PASS;
}

extern "C" int fepor_battle_held_rate(void) { return RATE; }

extern "C" int fepor_battle_cut(void) {
  if (!HELD || PREVIEW_IS_OPEN || !fepor_hold_a_down()) return 0;
  const Procs P = look();
  return P.SCENE && !P.READING;
}

extern "C" int fepor_battle_cut_picture(void) { return CUT_LAST; }

extern "C" int fepor_battle_bar_ticks(int TICKS) { return std::min(TICKS, BAR_PICTURES * fepor_hold_a_rate(speed()) / 2); }

extern "C" int fepor_battle_silent(const char *NAME) {
  if (!CUTTING) return 0;
  for (int i = 0; i < STARTED_COUNT; ++i) {
    if (std::strcmp(STARTED[i], NAME) == 0) return 1;
  }
  if (STARTED_COUNT < static_cast<int>(std::size(STARTED)) && std::strlen(NAME) < sizeof(STARTED[0])) std::strcpy(STARTED[STARTED_COUNT++], NAME);
  return 0;
}

extern "C" int fepor_pace_battle_updates(int DONE) {
  // the scene is this option's own at any speed, so the map speed never reaches it
  if (!playing()) return FEPOR_PACE_PASS;
  const int CHOICE = fepor_option_int(FEPOR_OPT_GAME_BATTLE_SPEED);
  if (CHOICE == 0) return FEPOR_PACE_ONE;
  if (look().READING) {
    // it may have come with the update before, which ends the picture
    if (DONE > 0) return FEPOR_PACE_PASS;
    ++STATS.HELD;
    return FEPOR_PACE_ONE;
  }
  if (DONE == 0) ++STATS.FRAMES;
  return fepor_pace_of_choice(CHOICE);
}

extern "C" void fepor_battle_pace_stats(FeporBattlePaceStats *OUT) {
  *OUT = STATS;
  OUT->EXTRA = fepor_update_count(FEPOR_PACE_BATTLE);
}
