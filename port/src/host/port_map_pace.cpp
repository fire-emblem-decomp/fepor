// the skip of the phases the player does not control, and the map speed. see include/game/port_map_pace.h
#include "m2c/m2c_prelude.h"

#include <dolphin/gx.h>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/unit_gets_item_script.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/port_audio.h"
#include "game/port_battle_pace.h"
#include "game/port_clock.h"
#include "game/port_hold_a.h"
#include "game/port_interp.h"
#include "game/port_map_pace.h"
#include "game/port_monkey.h"
#include "game/port_options.h"
#include "game/port_runtime.h"
#include "game/port_update_pace.h"
#include "game/port_video_mode.h"
#include "game/proto/unit_stats.h"
#include "game/proto/menu_functions.h"
#include "game/proto/event_functions_apart.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/sound_manager.h"
#include "game/battle/battle_scene_record.h"
#include "port_button_icons.hpp"
#include "port_env.hpp"
#include "port_pc_text.hpp"

extern "C" u8 PREVIEW_IS_OPEN;
extern "C" struct MenuMgr80375B28 *lbl_80375B28;

namespace {

// the scans of tools/ read this file without sdl's headers
u64 now_ns() {
  return static_cast<u64>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
}

// the skip
bool SKIPPING;
bool WANTED;
// the skip that runs or is wanted is one battle's, not the phase's
bool ONE_BATTLE;
bool WANTED_BATTLE;
// the full experience bar is shown for this many pictures before the rest of the battle is skipped too, once a battle
constexpr int EXP_PICTURES = 25;
int SHOWING;
bool EXP_SHOWN;
bool SKIP_ON_MAP;
// hidden pictures in a row. one battle is mostly over before a sign could be read
int HIDDEN_PICTURES;
constexpr int SIGN_AFTER = 25;
// buttons that stay hidden from the game until they are let go
u16 HELD_BACK[4];
u16 BEFORE[4];
// START presses that still count as part of the skip after it brought the player's phase
int GRACE;
constexpr int GRACE_READS = 30;
bool FRAME_HIDDEN;
u64 FRAME_START;
// updates in a row an event script outlived. a script that only checks something is gone after the update that ran it
int EVENT_AGE;
unsigned int SKIP_UPDATES;
unsigned long long SKIP_TICK0;
u64 SKIP_NS0;

// a run on the tick clock has no real time to fill, so it takes a fixed number of updates a tick
constexpr int TICKED_UPDATES = 40;

// how long the note about START stays at the begin of a phase, in ticks, and its fade
constexpr unsigned long long HINT_TICKS = 200;
constexpr int HINT_STEP = 0x19;

// notices that were up when the skip began. they go away by themselves, only a new one stops the skip
bool OLD_NOTICE[256];

// what runs on the map after an update
struct Scene {
  bool MAP = false;
  bool EVENT = false;
  // a unit of the player's walks, fights or heals on the map, or the phase banner slides through
  bool ACTION = false;
  bool WALK = false;
  bool BANNER = false;
  // the battle scene, which has a speed of its own
  bool BATTLE_SCENE = false;
  // the way into a battle scene, the scene and the way back, and a fight on the map
  bool KIRI = false;
  bool MAP_FIGHT = false;
  bool ATTACK = false;
  // the experience bar has reached its end and its window waits
  bool EXP_FULL = false;
  const char *PANEL = nullptr;
  const char *SHOWN = nullptr;
};

template <size_t N> const char *among(const char *NAME, const char *const (&NAMES)[N]) {
  for (const char *ONE : NAMES) {
    if (std::strcmp(NAME, ONE) == 0) return ONE;
  }
  return nullptr;
}

// processes that show something the player answers or has to see
const char *const SHOWN_NAMES[] = {
  "E_Talk", "E_TalkWindow", "E_TutEvent", "E_TI", "E_Menu", "E_GameOver", "E_CC", "E_Title",
};

const char *const ACTION_NAMES[] = {
  "E_UnitAway", "E_AttackSeq", "E_FragSeq", "E_RodSeq", "E_HamSeq", "E_WarpSeq", "E_StealSeq", "E_SweepSeq", "E_OpenSeq", "E_RocDam",
  "E_FallSeq", "E_GetoffPitfall", "E_RoundBeast", "E_RoundEarth", "E_RoundSky",
};

Scene look() {
  Scene S;
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    // the prompt for an item no hand is free for has no name
    if (PROC->START == lbl_80291328) S.SHOWN = "full inventory";
    const bool NOTICE = PROC->START && PROC->NAME && std::strcmp(PROC->NAME, "E_Popup") == 0;
    if (!SKIPPING || !NOTICE) OLD_NOTICE[i] = NOTICE;
    if (NOTICE && !OLD_NOTICE[i]) S.SHOWN = "notice";
    if (!PROC->START || !PROC->NAME || PROC->NAME[0] != 'E') continue;
    const char *NAME = PROC->NAME;
    S.KIRI = S.KIRI || std::strcmp(NAME, "E_KiriEnt") == 0;
    S.MAP_FIGHT = S.MAP_FIGHT || std::strcmp(NAME, "E_OnBtSeq") == 0;
    S.ATTACK = S.ATTACK || std::strcmp(NAME, "E_AttackSeq") == 0;
    if (std::strcmp(NAME, "E_LevelUp") == 0) S.PANEL = "level up";
    if (std::strcmp(NAME, "E_ClsChg") == 0) S.PANEL = "class change";
    if (std::strcmp(NAME, "E_FrameWaitAnyKey") == 0) {
      const Proc802B0BB8 *PARENT = PROC->PARENT;
      S.EXP_FULL = S.EXP_FULL || (reinterpret_cast<uptr>(PARENT) >= 8 && PARENT->NAME && std::strcmp(PARENT->NAME, "E_ExpWindow") == 0);
    }
    if (std::strcmp(NAME, "E_BMapMain") == 0) S.MAP = true;
    else if (std::strcmp(NAME, "E_Event") == 0) S.EVENT = true;
    else if (std::strcmp(NAME, "E_PhaseChange") == 0) S.BANNER = true;
    else if (std::strcmp(NAME, "E_KiriEnt") == 0 || std::strcmp(NAME, "E_LevelUp") == 0 || std::strcmp(NAME, "E_ClsChg") == 0) S.BATTLE_SCENE = true;
    else if (std::strcmp(NAME, "E_UnitWalk") == 0) S.ACTION = S.WALK = true;
    else if (among(NAME, ACTION_NAMES)) S.ACTION = true;
    else if (!S.SHOWN) S.SHOWN = among(NAME, SHOWN_NAMES);
  }
  return S;
}

// what the map speed covers: every step of the other armies' phases, and in the player's the moves and battles he has given
bool sped(const Scene &S) {
  if (!S.MAP || S.EVENT || S.SHOWN || S.BATTLE_SCENE) return false;
  // game.fast_transitions cuts the banner already
  if (S.BANNER) return fepor_option_int(FEPOR_OPT_GAME_FAST_TRANSITIONS) == 0;
  return S.ACTION || lbl_8033A708.PHASE != 0;
}

// game.hold_a_speed on the map: twice the speed the map has anyway, 6x at most. updates in halves
constexpr int HOLD_MOST = 12;
// how many pictures A has to be down first. the press that chose a tile is the frame its walk begins, and a walk is over in a second or two, so that
// one counts after 0.14 s, which a tap stays under. a press made while something moves counts after 0.3 s, as in a battle
constexpr int HOLD_OLD = 7;
constexpr int HOLD_NEW = 15;
FeporHoldA HOLD_A;
int A_HELD;
// updates in halves it gives the picture
int MAP_RATE;

// what a held A may double: a walk, a fight or a staff on the map, of any army
bool holds(const Scene &S) {
  if (!S.MAP || S.EVENT || S.SHOWN || S.BATTLE_SCENE) return false;
  // from the second playthrough on the original walks faster itself while A is down (hurries in unit_motion.c)
  if (S.WALK && lbl_8033A708.PLAYTHROUGH >= 2) return false;
  return S.ACTION;
}

// the flags the game sets when the chapter's goal is reached or the lord has fallen
bool chapter_over() {
  EventFlagTable *FLAGS = &lbl_8033A708.EVENT_FLAGS;
  static char COMPLETE[] = "gf_complete";
  static char GAME_OVER[] = "gf_gameover";
  return EventFlagGet(FLAGS, COMPLETE) || EventFlagGet(FLAGS, GAME_OVER);
}

// why a skip can't go on, or nullptr
const char *obstacle(const Scene &S) {
  if (lbl_8033A708.PHASE == 0) return "player phase";
  if (!S.MAP) return "map closed";
  if (chapter_over()) return "chapter over";
  if (S.SHOWN) return S.SHOWN;
  // START belongs to an event that runs. one that starts in a skip may be over at once
  if (SKIPPING ? EVENT_AGE >= 2 : S.EVENT) return "event";
  return nullptr;
}

// START skips one battle here: any battle scene, and in the player's phase a fight on the map. in another army's phase the map's START is the
// phase's, which covers the fight
bool in_battle(const Scene &S) { return !PREVIEW_IS_OPEN && (S.KIRI || (S.MAP_FIGHT && lbl_8033A708.PHASE == 0)); }

// why the skip of one battle can't go on, or nullptr
const char *battle_obstacle(const Scene &S) {
  if (S.PANEL) return S.PANEL;
  if (S.SHOWN) return S.SHOWN;
  if (SKIPPING ? EVENT_AGE >= 2 : S.EVENT) return "event";
  // a fight on the map ends with the attack, the way back from a scene with the scene
  if (SKIPPING && !S.KIRI && !(SKIP_ON_MAP && S.ATTACK)) return "battle over";
  return nullptr;
}

// FEPOR_EVENT_TRACE=1 prints each change of the phase, for the time tables
void trace_phase() {
  static const bool ON = env_is("FEPOR_EVENT_TRACE");
  static int LAST = -1;
  if (!ON || LAST == lbl_8033A708.PHASE) return;
  LAST = lbl_8033A708.PHASE;
  std::printf("fepor: pace phase %d turn %d tick %llu\n", LAST, lbl_8033A708.TURN, fepor_tick_count());
}

// sound effects refused in the update that runs. the ones of the update that ends a skip belong to what the player is about to see
struct Effect {
  char NAME[64];
  s32 VOLUME;
};
Effect REFUSED[4];
int REFUSED_COUNT;

// where a skip begins and ends in the sound recording of a replay case
void trace_sound(const char *WHAT) {
  if (std::getenv("FEPOR_AUDIO_TRACE")) std::fprintf(stderr, "fepor: skip %s sound %llu\n", WHAT, static_cast<unsigned long long>(fepor_audio_dump_frames()));
}

// what frame interpolation had counted when a skip ended, and the updates until the frame after it has asked
FeporInterpStats INTERP0;
int ASK_IN;

void trace_interp() {
  FeporInterpStats NOW;
  fepor_interp_stats(&NOW);
  std::printf("fepor: skip left %u frames unpaired, recorded %u, without a camera %u, extra %u\n", NOW.SKIP_NO_PREV - INTERP0.SKIP_NO_PREV,
              NOW.FRAMES_RECORDED - INTERP0.FRAMES_RECORDED, NOW.SKIP_NO_PASS - INTERP0.SKIP_NO_PASS, NOW.FRAMES_EXTRA - INTERP0.FRAMES_EXTRA);
}

void begin_skip() {
  SKIPPING = true;
  ONE_BATTLE = WANTED_BATTLE;
  SKIP_ON_MAP = ONE_BATTLE && !look().KIRI;
  SHOWING = 0;
  EXP_SHOWN = false;
  HIDDEN_PICTURES = 0;
  EVENT_AGE = 0;
  SKIP_UPDATES = 0;
  REFUSED_COUNT = 0;
  SKIP_TICK0 = fepor_tick_count();
  SKIP_NS0 = now_ns();
  trace_sound("begin");
  std::printf("fepor: skip begin tick %llu phase %d turn %d%s\n", SKIP_TICK0, lbl_8033A708.PHASE, lbl_8033A708.TURN,
              !ONE_BATTLE ? "" : SKIP_ON_MAP ? " map battle" : " battle");
}

void end_skip(const char *REASON) {
  SKIPPING = false;
  SHOWING = 0;
  trace_sound("end");
  fepor_interp_stats(&INTERP0);
  ASK_IN = fepor_option_int(FEPOR_OPT_GRAPHICS_FRAME_INTERPOLATION) ? 4 : 0;
  for (int i = 0; i < REFUSED_COUNT; ++i) SFXPlay(REFUSED[i].NAME, REFUSED[i].VOLUME);
  for (u16 &MASK : HELD_BACK) MASK = 0xFFFF;
  GRACE = ONE_BATTLE || lbl_8033A708.PHASE == 0 ? GRACE_READS : 0;
  // an anchor for the input scripts of the replay cases
  if (ONE_BATTLE) fepor_input_anchor_next_poll("fepor: battle skipped");
  else if (lbl_8033A708.PHASE == 0) fepor_input_anchor_next_poll("fepor: phase skipped");
  std::printf("fepor: skip end tick %llu reason %s phase %d turn %d updates %u ticks %llu real_ms %llu\n", fepor_tick_count(), REASON,
              lbl_8033A708.PHASE, lbl_8033A708.TURN, SKIP_UPDATES, fepor_tick_count() - SKIP_TICK0,
              static_cast<unsigned long long>((now_ns() - SKIP_NS0) / 1000000));
}

// tests only: the replay routes were recorded before the option was on by default, so the harness sets FEPOR_TEST_SKIP_PHASE=0 for every
// case that doesn't name the option
bool skip_wanted() {
  static const bool OFF = env_is("FEPOR_TEST_SKIP_PHASE", "0");
  return !OFF && fepor_option_int(FEPOR_OPT_GAME_SKIP_ENEMY_PHASE);
}

// FEPOR_TEST_ANIMATION=<n> sets the battle animation setting of the save (0 scene, 1 map) for the replay cases
void test_animation() {
  static const char *const VALUE = std::getenv("FEPOR_TEST_ANIMATION");
  if (VALUE && *VALUE) lbl_8033A708.OPT.F.ANIMATION = std::atoi(VALUE);
}

// FEPOR_TEST_PACE_ITEM=1 gives the lord a copy of his first weapon in the first skip, the way a fallen enemy leaves one
void test_item() {
  static bool WAITING = std::getenv("FEPOR_TEST_PACE_ITEM") != nullptr;
  if (!WAITING) return;
  Proc802B0BB8 *PARENT = ProcFindByName("E_CP_Decide");
  if (!PARENT || ProcFindByName("E_CP_Perform")) return;
  WAITING = false;
  Unit802BB9C4 *LORD = lbl_802BB9C4;
  ItemSlot ITEM = *UnitGetItemChecked(LORD, 0);
  UnitReceiveItem(LORD, &ITEM, PARENT);
}

// tests only: FEPOR_TEST_START_IN_BATTLE=<seed> presses START at a moment of its own in every battle scene, up to 500 pictures in, in place of
// the presses of the route there. outside of battles those start no skip then. -1 says leave the pad alone
int test_start(const Scene &S) {
  static const char *const VALUE = std::getenv("FEPOR_TEST_START_IN_BATTLE");
  static u32 STATE = VALUE ? static_cast<u32>(std::atoi(VALUE)) : 0;
  static int WAIT = -1;
  if (!VALUE) return -1;
  if (!S.KIRI) {
    WAIT = -1;
    return -1;
  }
  if (WAIT < 0) {
    STATE = STATE * 1664525u + 1013904223u;
    WAIT = static_cast<int>((STATE >> 16) % 500) + 1;
  }
  return WAIT > 0 && --WAIT == 0;
}

// the note's words, in the place the game has for the text form of its button hints
void hint_text(int ALPHA) {
  static const fepor_pc::Words WORDS = {{"START: Skip", "START: Überspringen", "START : Passer", "START: Saltar", "START: Salta"}};
  std::string TEXT = fepor_pc::encode(WORDS.IN[static_cast<int>(fepor_pc::language(SYSTEM_RECORD.lang))]);
  TEXT = fepor_icons::with_button(TEXT, "START", 0x32);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 299.0f, 1.0f);
  Gfx2DStateTexture(nullptr, 0x13);
  Gfx2DStateAlpha(static_cast<u8>(ALPHA));
  Gfx2DStateEnd();
  const int WIDTH = TextWidth(TEXT.data(), -1, 1.0f);
  TextQueueStyled(static_cast<s16>(304 - WIDTH / 2), 0x197, 1, 1, 0, TEXT.c_str(), 1.0f, 0.0f);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}

// the updates of a hidden frame fill the retrace period but for what the present takes
bool time_left(int DONE) {
  if (fepor_speed_enabled()) return DONE < TICKED_UPDATES;
  const u64 PERIOD = 1000000000ull / (fepor_tv_format() == VI_PAL ? 50 : 60);
  return now_ns() - FRAME_START < PERIOD * 7 / 10;
}

} // namespace

extern "C" {

int fepor_pace_skip_updates(int DONE) {
  if (DONE == 0) {
    trace_phase();
    MAP_RATE = 0;
    // here and not in the map's own answer, because this one is asked in every picture
    A_HELD = fepor_hold_a(&HOLD_A, !SKIPPING && holds(look()), HOLD_NEW, HOLD_OLD);
    if (ASK_IN > 0 && --ASK_IN == 0) trace_interp();
    if (WANTED && !SKIPPING) {
      WANTED = false;
      const Scene S = look();
      if (WANTED_BATTLE ? !in_battle(S) || battle_obstacle(S) : obstacle(S) != nullptr) return FEPOR_PACE_PASS;
      begin_skip();
      // this frame holds the last picture of the map
      return FEPOR_PACE_ONE;
    }
  }
  if (!SKIPPING) return FEPOR_PACE_PASS;
  if (DONE == 0) HIDDEN_PICTURES = SHOWING > 0 ? 0 : HIDDEN_PICTURES + 1;
  ++SKIP_UPDATES;
  const Scene S = look();
  EVENT_AGE = S.EVENT ? EVENT_AGE + 1 : 0;
  if (const char *REASON = ONE_BATTLE ? battle_obstacle(S) : obstacle(S)) {
    end_skip(REASON);
    return FEPOR_PACE_ONE;
  }
  if (ONE_BATTLE && S.EXP_FULL && !EXP_SHOWN) {
    EXP_SHOWN = true;
    SHOWING = EXP_PICTURES;
    std::printf("fepor: skip shows the experience tick %llu\n", fepor_tick_count());
    return FEPOR_PACE_ONE;
  }
  if (SHOWING > 0 && DONE == 0 && --SHOWING > 0) return FEPOR_PACE_ONE;
  REFUSED_COUNT = 0;
  test_item();
  return time_left(DONE) ? FEPOR_PACE_ANOTHER : FEPOR_PACE_ONE;
}

int fepor_pace_map_updates(int) {
  const Scene S = look();
  const int USUAL = sped(S) ? fepor_pace_of_choice(fepor_option_int(FEPOR_OPT_GAME_MAP_SPEED)) : FEPOR_PACE_ONE;
  // a menu or a dialogue may have come with the last update
  if (A_HELD && holds(S)) return MAP_RATE = std::min(2 * USUAL, HOLD_MOST);
  return USUAL > FEPOR_PACE_ONE ? USUAL : FEPOR_PACE_PASS;
}

int fepor_map_held_rate(void) { return MAP_RATE; }

int fepor_pace_hidden_now(void) { return SKIPPING && SHOWING == 0; }

int fepor_pace_bar_ticks(void) { return SKIPPING && ONE_BATTLE ? EXP_PICTURES + 1 : 0; }

int fepor_pace_hidden(void) {
  if (!fepor_pace_hidden_now()) return 0;
  FRAME_START = now_ns();
  FRAME_HIDDEN = true;
  return 1;
}

int fepor_pace_hidden_copy(void) {
  static u32 NOWHERE[8];
  static bool COPIED;
  if (!FRAME_HIDDEN) {
    // aurora keeps that copy, a picture of the whole screen, until it is told
    if (COPIED && !SKIPPING) {
      COPIED = false;
      fepor_texture_memory_freed(NOWHERE, sizeof(NOWHERE));
    }
    return 0;
  }
  FRAME_HIDDEN = false;
  COPIED = true;
  // aurora shows the last display copy again. the fades still drew into the frame buffer, so a copy to nowhere clears it
  GXSetTexCopySrc(0, 0, 640, 448);
  GXSetTexCopyDst(640, 448, GX_TF_RGB565, GX_FALSE);
  GXCopyTex(NOWHERE, GX_TRUE);
  return 1;
}

int fepor_pace_skipping(void) { return SKIPPING && !ONE_BATTLE; }

int fepor_pace_silent(const char *NAME, int VOLUME) {
  if (fepor_battle_silent(NAME)) return 1;
  // what an event script starts with is part of what the player sees of it
  if (!SKIPPING || ProcFindByName("E_Event")) return 0;
  if (REFUSED_COUNT < 4 && std::strlen(NAME) < sizeof(REFUSED[0].NAME)) {
    std::strcpy(REFUSED[REFUSED_COUNT].NAME, NAME);
    REFUSED[REFUSED_COUNT++].VOLUME = VOLUME;
  }
  return 1;
}

void fepor_pace_hint(int FREE) {
  static int ALPHA;
  static int PHASE;
  static unsigned long long SINCE;
  if (PHASE != lbl_8033A708.PHASE) {
    PHASE = lbl_8033A708.PHASE;
    SINCE = fepor_tick_count();
  }
  const bool SHOW = FREE && PHASE != 0 && !SKIPPING && !WANTED && skip_wanted() &&
    fepor_tick_count() - SINCE < HINT_TICKS && !obstacle(look());
  ALPHA = SHOW ? std::min(ALPHA + HINT_STEP, 0xFF) : std::max(ALPHA - HINT_STEP, 0);
  if (ALPHA == 0 || SKIPPING) return;
  // the strip CtrlInfoDraw draws for the text form of the button hints
  const GXColor CLEAR = {0, 0, 0, 0};
  const GXColor BLACK = {0, 0, 0, 0xFF};
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 300.0f, 1.0f);
  Gfx2DStateTexture(nullptr, 0x12);
  Gfx2DStateAlpha(static_cast<u8>(ALPHA));
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetCorner1(0.0f, 390.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(608.0f, 420.0f, 0.0f, 0.0f);
  Gfx2DSetCornerColors(CLEAR, CLEAR, BLACK, BLACK);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 420.0f, 608.0f, 60.0f);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DEndDraw();
  hint_text(ALPHA);
}

void fepor_pace_battle_hint(void) {
  static int ALPHA;
  const BattleScene800CB1F4 *SCENE = reinterpret_cast<const BattleScene800CB1F4 *>(lbl_80375B28);
  // while the units stand before the first blow, when their names are up
  const bool STAND = SCENE && !SCENE->FINISHED && SCENE->state <= 5 && SCENE->NEXT_ACTION <= 1;
  if (!SCENE || SKIPPING) {
    ALPHA = 0;
    return;
  }
  const bool SHOW = STAND && !WANTED && !fepor_battle_held_rate() && skip_wanted() && lbl_8033A708.OPT.F.CONTROL_INFO != 2 && in_battle(look()) && !battle_obstacle(look());
  ALPHA = SHOW ? std::min(ALPHA + HINT_STEP, 0xFF) : std::max(ALPHA - HINT_STEP, 0);
  if (ALPHA > 0) hint_text(ALPHA);
}

const char *fepor_pace_sign(void) {
  if (!fepor_pace_hidden_now() || (ONE_BATTLE && HIDDEN_PICTURES < SIGN_AFTER)) return nullptr;
  static const char *const WORDS[] = {"Skipping", "Wird \xC3\xBC" "bersprungen", "Passage en cours", "Saltando", "Salto in corso"};
  return WORDS[static_cast<int>(fepor_pc::language(SYSTEM_RECORD.lang))];
}

void fepor_pace_pad(void) {
  fepor_monkey_pad(&PAD_STATUSES[PLAYER_PAD->chan]);
  test_animation();
  if (GRACE > 0) --GRACE;
  const int TEST = SKIPPING ? -1 : test_start(look());
  for (int i = 0; i < 4; ++i) {
    PADStatus &PAD = PAD_STATUSES[i];
    if (TEST >= 0 && i == PLAYER_PAD->chan) PAD.button = TEST ? PAD.button | PAD_BUTTON_START : PAD.button & ~PAD_BUTTON_START;
    const u16 NOW = PAD.button;
    HELD_BACK[i] &= NOW;
    if (GRACE > 0) HELD_BACK[i] |= NOW & PAD_BUTTON_START;
    if (i == PLAYER_PAD->chan && (NOW & ~BEFORE[i] & PAD_BUTTON_START) && !SKIPPING && GRACE == 0 && skip_wanted()) {
      const Scene S = look();
      const bool BATTLE = in_battle(S);
      static const bool BATTLES_ONLY = std::getenv("FEPOR_TEST_START_IN_BATTLE") != nullptr;
      if (BATTLE || (lbl_8033A708.PHASE != 0 && !BATTLES_ONLY)) {
        if (const char *REASON = BATTLE ? battle_obstacle(S) : obstacle(S)) {
          std::printf("fepor: skip refused tick %llu reason %s\n", fepor_tick_count(), REASON);
        } else {
          WANTED = true;
          WANTED_BATTLE = BATTLE;
          HELD_BACK[i] |= PAD_BUTTON_START;
        }
      }
    }
    BEFORE[i] = NOW;
    PAD.button = SKIPPING ? 0 : PAD.button & ~HELD_BACK[i];
    if (SKIPPING) {
      PAD.stickX = PAD.stickY = PAD.substickX = PAD.substickY = 0;
      PAD.triggerLeft = PAD.triggerRight = 0;
    }
  }
}

}
