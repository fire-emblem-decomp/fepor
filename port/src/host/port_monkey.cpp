// input for long test runs. nothing here runs without one of its settings
//   FEPOR_MONKEY=<seed>        seeded random buttons and sticks, one decision per pad read, never from the game's generator
//   FEPOR_BOT=<seed>           a simple player: moves units next to enemies, picks menu rows, ends turns. some random
//                              input is mixed in, and everything outside the map is the random input
//   FEPOR_MONKEY_START=<a>|<b> the milestones that hand over from the input script, "boot" for the first pad read
//   FEPOR_MONKEY_TAPE=<file>   records every change of the pad as "frame buttons sx sy cx cy l r"
//   FEPOR_MONKEY_PLAY=<file>   plays such a file instead, so a run replays without the code that chose its input
//   FEPOR_TEST_EVENTS=<script>:<first>[:<last>[:skip]] runs the events of a loaded script one after the other, whatever their conditions
//                              say, each from the cursor on the map. with skip a press of START follows each. with branch (sanitizer build)
//                              each runs until its branches have gone both ways. base takes the conversations of the base instead
//   FEPOR_TEST_COMMAND=<row>   (-1 ends the turn instead) the unit under the cursor stays where it is and takes this row of its command menu, then every target and
//                              question is answered with A until the map waits again. with FEPOR_TEST_CARRY=<PID> it carries that unit,
//                              and FEPOR_TEST_SEED=<n> picks other targets. with FEPOR_TEST_YES=1 answers its questions with yes, FEPOR_TEST_HELP=1 the help of every row is read first
//   FEPOR_TEST_WIN=<n>         wins n chapters or parts of one in their first turn: sets the goal's flag, ends the turn and goes on through
//                              the saves, the bases and the preparations to the next map
//   FEPOR_TEST_DEAD=<pid>:<pid>  with FEPOR_TEST_WIN: these units of the army fall first, the way the game does it. "random:<seed>" takes each but
//                              ike with 4 in 10. FEPOR_TEST_SKIP=1 skips the events with start
//   FEPOR_TEST_LESSONS=<n>     every lesson of the Guide from the n-th on, one after the other
//   FEPOR_TEST_AGAIN=1         with FEPOR_TEST_LESSONS: the first time a lesson asks at its end, it is played again
//   FEPOR_TEST_LEAVE=<seed>    with FEPOR_TEST_LESSONS or FEPOR_TEST_WIN: each lesson is left at a random moment with START and Quit, or begins again a few times. "once": only the
//                              first one that runs an event of its map, during that event, and then all of them are played from the first on
//   FEPOR_TEST_LEFTOVERS=1     prints what is alive whenever the map waits for the player and on the title: processes, script threads, scripts,
//                              flags and free memory. two such lines of one run should be alike, whatever was left in the middle in between
//   FEPOR_TEST_TALKS=<file>    the same for the messages named in a file, one a line, those that are loaded
//   FEPOR_MONKEY_STAYS=1       seldom presses B and never START, for runs that should stay on the screen they begin on
//   FEPOR_MONKEY_RAPID=1       a, b, directions and y one to ten reads apart, never START, and stays in a base: for windows that still
//                              slide when the next press comes
//   FEPOR_MONKEY_RAPID=map     the same for the map: picks, moves, map menu, lessons, suspends and START, and a new button on every tick or two while
//                              the screen fades or something of the map has just gone
//   FEPOR_TEST_CHANGES=1       prints what the last tick took away: units, the map, the player's phase, the unit under a cursor that stands still
//   FEPOR_TEST_PRESS=<frame>:<buttons in hex>[,...]  adds a press to whatever plays, for one pad read. FEPOR_TEST_PRESS_FOR=<n> plays random input
//                              for n reads after the last one and ends the run
//   FEPOR_TEST_EDGE=<n>        with any player here: a press on every read while the screen fades or something of the map has just gone, each
//                              button in turn from the n-th on (13 of them). from 13 on every second read
//   FEPOR_MONKEY_SPEEDUPS=1    also holds A and presses START now and then, for the options that act on them
// a line every 3000 reads names the place and a hash of the game state, which two runs of one seed have in common.
// the state checks print "fepor: fz1 invariant" and do not end the run
#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/system/rnd_seeds.h"
#include "game/map/map_objects_list.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/bases/bases_ids.h"
#include "game/event/event_ids.h"
#include "game/menu/menu_scripts.h"
#include "game/event/event_work.h"
#include "game/map/player_phase_script.h"
#include "game/event/event_search_key.h"
#include "game/screen/tutorial_menu_work.h"
#include "game/battle/battle_record.h"
#include "game/map/map_camera_lock.h"
#include "game/script/vm_record.h"
#include "game/script/event_vm_threads.h"
#include "game/system/arena_heaps.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/sound/sound_volumes.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/map/map_grids.h"
#include "game/port_asan.h"
#include "game/port_boot.h"
#include "game/port_monkey.h"
#include "game/map/sally_ids.h"
#include "game/port_runtime.h"
#include "game/port_vm_cover.h"
#include "game/unit/skill_ids.h"
#include "game/gfx/fade_modes.h"
#include "game/gfx/thp_player_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/bm_state.h"
#include "game/proto/unit_stats.h"
#include "game/proto/map_route.h"
#include "game/proto/tutorial_menu.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/fade.h"
#include "game/system/pad_record.h"

#include <dolphin/pad.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <map>
#include <string>
#include <utility>
#include <vector>

PORT_C_BEGIN
extern ProcWord lbl_80297490[19];
extern ProcWord TUTORIAL_SCRIPT[82];
PORT_C_END

namespace {

struct Pad {
  u16 BUTTONS = 0;
  s8 SX = 0, SY = 0, CX = 0, CY = 0;
  u8 L = 0, R = 0;
  bool operator==(const Pad &O) const {
    return BUTTONS == O.BUTTONS && SX == O.SX && SY == O.SY && CX == O.CX && CY == O.CY && L == O.L && R == O.R;
  }
};

struct TapeRow {
  unsigned int FRAME;
  Pad PAD;
};

enum class Kind { OFF, MONKEY, BOT, PLAY, EVENTS, COMMAND, LESSONS, WIN };

struct State {
  Kind KIND = Kind::OFF;
  bool BEGUN = false;
  u64 RNG = 0;
  std::string START;
  std::FILE *TAPE = nullptr;
  std::vector<TapeRow> ROWS;
  size_t NEXT = 0;
  Pad NOW;
  // reads left of the current press and of the pause after it
  int HOLD = 0;
  int GAP = 0;
  unsigned int POLLS = 0;
  // how fast this seed plays
  int PACE = 6;
  bool LEAVES = false;
  // a queue of buttons with the pause after each
  struct Step { u16 BUTTONS; int GAP; };
  std::vector<Step> QUEUE;
  // random input for this many reads
  int BURST = 0;
  // the bot's move
  int PLACE = 0;
  int WANT_X = -1, WANT_Y = -1;
  int MOVES = 0;
  int LAST_X = -1, LAST_Y = -1, STILL = 0;
  // quarter turns between an arrow and the way it moves the cursor, which follow the camera, and the arrow pressed last
  int TURNED = 0;
  int ARROW = -1;
  int MENU_STEPS = 0;
  int MAP_STEPS = 0;
  int ROW = 0;
  int PRESSES = 0;
  int IDLE_STEPS = 0;
  // the last read that saw something change, for the stuck report
  u64 LAST_HASH = 0;
  s32 LAST_MOVIE = 0;
  unsigned int CHANGED_AT = 0;
  bool STUCK = false;
  bool ON_TITLE = false;
  unsigned int TITLES = 0;
  // the events of FEPOR_TEST_EVENTS: the script, the next one and the last, and how many decisions the map was idle or an event ran
  std::string SCRIPT;
  int EVENT = 0;
  int LAST_EVENT = 1 << 20;
  bool SKIPS = false;
  bool FLIPS = false;
  int TRIES = 0;
  int REACHED = 0;
  bool EVENTS_OVER = false;
  bool BASE = false;
  std::vector<std::string> TALKS;
  int IDLE = 0;
  int RAN = 0;
  // reads in a row a broken rule was seen
  int BAD_HP = 0;
  int BAD_TILE = 0;
};

State S;

u32 roll() {
  // splitmix64
  u64 Z = (S.RNG += 0x9E3779B97F4A7C15ull);
  Z = (Z ^ (Z >> 30)) * 0xBF58476D1CE4E5B9ull;
  Z = (Z ^ (Z >> 27)) * 0x94D049BB133111EBull;
  return static_cast<u32>((Z ^ (Z >> 31)) >> 32);
}

int below(int LIMIT) { return static_cast<int>(roll() % static_cast<u32>(LIMIT)); }
bool chance(int PERCENT) { return below(100) < PERCENT; }

const Proc802B0BB8 *proc_named(const char *NAME) {
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START && PROC->NAME && std::strcmp(PROC->NAME, NAME) == 0) return PROC;
  }
  return nullptr;
}

// the loops of the player phase's script (E_BMapPlph): the cursor on the map, the tile a picked unit goes to and the map menu
constexpr int LOOP_CURSOR = 1;
constexpr int LOOP_TILE = 4;
constexpr int LOOP_MAP_MENU = 7;

// the numbered loop of a script a process is in: 0x1001 is a label and 0x100C a jump, the number sits above both
int script_loop(const Proc802B0BB8 *PROC, int PAST = 0) {
  int LABEL = -1;
  for (const ProcWord *W = PROC->START; W <= PROC->PC - PAST; ++W) {
    if ((*W & 0xFFFF) == 0x1001 && *W < 0x100000) LABEL = static_cast<int>(*W >> 16);
  }
  return LABEL;
}

void press(u16 BUTTONS, int GAP, int HOLD = 1) {
  S.NOW = Pad{};
  S.NOW.BUTTONS = BUTTONS;
  if (BUTTONS & PAD_TRIGGER_L) S.NOW.L = 255;
  if (BUTTONS & PAD_TRIGGER_R) S.NOW.R = 255;
  S.HOLD = HOLD;
  S.GAP = GAP;
}

void press_queued() {
  const State::Step STEP = S.QUEUE.front();
  S.QUEUE.erase(S.QUEUE.begin());
  press(STEP.BUTTONS, STEP.GAP);
}

s8 stick() { return static_cast<s8>(below(3) == 0 ? below(161) - 80 : (below(2) ? 80 : -80)); }

// one random action. in the menus before a game A leads back into the saved chapter
void random_action(bool FRONT_END) {
  static constexpr u16 ARROWS[] = {PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT};
  static constexpr u16 REST[] = {PAD_BUTTON_X, PAD_BUTTON_Y, PAD_TRIGGER_Z, PAD_TRIGGER_L, PAD_TRIGGER_R};
  const int GAP = 1 + below(S.PACE * 2);
  int PICK = below(1000);
  static const char *const STAYS = std::getenv("FEPOR_MONKEY_STAYS");
  if (STAYS && ((PICK >= 660 && PICK < 760 && below(4)) || (PICK >= 760 && PICK < 790) || PICK >= 999)) PICK = below(660);
  if (FRONT_END && PICK < 800) {
    press(PICK < 700 ? PAD_BUTTON_A : PAD_BUTTON_START, 10 + below(20));
  } else if (PICK < 400) {
    press(PAD_BUTTON_A, GAP);
  } else if (PICK < 660) {
    press(ARROWS[below(4)], GAP, below(5) ? 1 + below(3) : 5 + below(40));
  } else if (PICK < 760) {
    press(PAD_BUTTON_B, GAP);
  } else if (PICK < 790) {
    press(PAD_BUTTON_START, GAP);
  } else if (PICK < 880) {
    press(REST[below(5)], GAP, below(4) ? 1 : 5 + below(60));
  } else if (PICK < 930) {
    S.NOW = Pad{};
    S.NOW.SX = stick();
    S.NOW.SY = stick();
    S.HOLD = 2 + below(60);
    S.GAP = GAP;
  } else if (PICK < 955) {
    S.NOW = Pad{};
    S.NOW.CX = stick();
    S.NOW.CY = stick();
    S.HOLD = 2 + below(60);
    S.GAP = GAP;
  } else if (PICK < 975) {
    // two buttons at once
    press(static_cast<u16>(1u << below(4) | (below(2) ? PAD_BUTTON_A : PAD_BUTTON_B)), GAP, 1 + below(4));
  } else if (PICK < 999) {
    press(0, 10 + below(80));
  } else {
    // every button but start, which with b and x restarts the game
    press(0x0F7F, GAP, 1 + below(60));
  }
}

// one press soon after the last. a with down held rushes a talk, so the menu behind it is there while its windows still slide
void rapid_action() {
  static constexpr u16 ARROWS[] = {PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT};
  static constexpr u16 REST[] = {PAD_BUTTON_X, PAD_TRIGGER_Z, PAD_TRIGGER_L, PAD_TRIGGER_R};
  const int GAP = 1 + below(10);
  const Proc802B0BB8 *BASES = proc_named("BasesProc");
  if (BASES && script_loop(BASES) == BASES_AT_ASK_EXIT) {
    press(PAD_BUTTON_B, GAP);
    return;
  }
  const int PICK = below(100);
  if (PICK < 34) press(PAD_BUTTON_A, GAP);
  else if (PICK < 46) press(PAD_BUTTON_A | PAD_BUTTON_DOWN, GAP, 3 + below(6));
  else if (PICK < 67) press(PAD_BUTTON_B, GAP);
  else if (PICK < 91) press(ARROWS[below(4)], GAP, below(5) ? 1 + below(3) : 5 + below(20));
  else if (PICK < 96) press(PAD_BUTTON_Y, GAP);
  else press(REST[below(4)], GAP);
}

// the read at which something of the map went last
unsigned int GONE_AT = 0;

const Unit802BB9C4 *unit_at(int X, int Y) {
  const u8 ID = lbl_802D49F8.units[X + Y * MAP802D49F8_STRIDE];
  return ID && ID <= std::size(lbl_802BB9C4) ? &lbl_802BB9C4[ID - 1] : nullptr;
}

bool on_map(const Unit802BB9C4 &U) {
  return U.PERSON && U.GROUP && U.GROUP->FACTION < 4 && U.HP > 0 && !(U.FLAGS & 4) && U.X >= 0 && U.Y >= 0 &&
    U.X < lbl_802D49F8.W && U.Y < lbl_802D49F8.H && unit_at(U.X, U.Y) == &U;
}

// map event types, as tools/port_save.py names them
constexpr int EVENT_SEIZE = 13;
constexpr int EVENT_ESCAPE = 14;
constexpr int EVENT_ARRIVE = 41;

// the tile a selected unit goes to: next to an enemy it can reach, else the reachable tile nearest to one or to a map event
void choose_tile() {
  struct Tile { int X, Y; };
  std::vector<Tile> NEAR, FAR, ALL;
  std::vector<Tile> ENEMIES;
  for (const Unit802BB9C4 &U : lbl_802BB9C4) {
    if (on_map(U) && U.GROUP->FACTION == 1) ENEMIES.push_back({U.X, U.Y});
  }
  const bool EVENT = MAP_OBJECTS.count > 0 && chance(25);
  Tile GOAL{-1, -1};
  if (EVENT) {
    const EvEntry80335B58 &E = MAP_OBJECTS.entries[below(std::min<s32>(MAP_OBJECTS.count, 64))];
    GOAL = {E.x, E.y};
  }
  int BEST = 1 << 20;
  Tile CLOSEST{lbl_802F99A8.X, lbl_802F99A8.Y};
  for (int Y = lbl_802D49F8.MIN_Y; Y < lbl_802D49F8.MAX_Y; ++Y) {
    for (int X = lbl_802D49F8.MIN_X; X < lbl_802D49F8.MAX_X; ++X) {
      if (X < 0 || Y < 0 || X >= 64 || Y >= 64 || !MindCanStopOn(static_cast<s8>(X), static_cast<s8>(Y))) continue;
      ALL.push_back({X, Y});
      int NEAREST = 1 << 20;
      for (const Tile &E : ENEMIES) NEAREST = std::min(NEAREST, std::abs(E.X - X) + std::abs(E.Y - Y));
      if (NEAREST == 1) NEAR.push_back({X, Y});
      if (NEAREST == 2) FAR.push_back({X, Y});
      const int AWAY = GOAL.X >= 0 ? std::abs(GOAL.X - X) + std::abs(GOAL.Y - Y) : NEAREST;
      if (AWAY < BEST) {
        BEST = AWAY;
        CLOSEST = {X, Y};
      }
    }
  }
  // ike goes for the tile that ends the chapter
  if (lbl_802F99A8.UNIT == UnitGetByPID("PID_IKE") && chance(85)) {
    int LEAST = 1 << 20;
    Tile END{-1, -1};
    for (s32 i = 0; i < std::min<s32>(MAP_OBJECTS.count, 64); ++i) {
      const EvEntry80335B58 &E = MAP_OBJECTS.entries[i];
      if (E.type != EVENT_SEIZE && E.type != EVENT_ESCAPE && E.type != EVENT_ARRIVE) continue;
      for (const Tile &T : ALL) {
        const int AWAY = std::abs(E.x - T.X) + std::abs(E.y - T.Y);
        if (AWAY < LEAST) {
          LEAST = AWAY;
          END = T;
        }
      }
    }
    if (END.X >= 0) {
      S.WANT_X = END.X;
      S.WANT_Y = END.Y;
      S.MOVES = 0;
      return;
    }
  }
  Tile PICK = CLOSEST;
  if (!ALL.empty() && chance(5)) PICK = ALL[below(static_cast<int>(ALL.size()))];
  else if (GOAL.X < 0 && !FAR.empty() && (NEAR.empty() || chance(30))) PICK = FAR[below(static_cast<int>(FAR.size()))];
  else if (GOAL.X < 0 && !NEAR.empty()) PICK = NEAR[below(static_cast<int>(NEAR.size()))];
  S.WANT_X = PICK.X;
  S.WANT_Y = PICK.Y;
  S.MOVES = 0;
}

// the arrows anticlockwise from right. with the camera as it starts the map's rows count upwards
constexpr u16 ARROWS_ROUND[] = {PAD_BUTTON_RIGHT, PAD_BUTTON_UP, PAD_BUTTON_LEFT, PAD_BUTTON_DOWN};

// which of them points along a move in tiles, -1 for no move or a slanted one
int way_of(int X, int Y) {
  if ((X == 0) == (Y == 0)) return -1;
  return X ? (X > 0 ? 0 : 2) : (Y > 0 ? 1 : 3);
}

// one step of the cursor towards the wanted tile, false once it is there
bool step_cursor() {
  const int X = static_cast<int>(lbl_8033A708.GRID_X);
  const int Y = static_cast<int>(lbl_8033A708.GRID_Y);
  // the c stick and some chapters turn the camera, so the last press says which way the arrows go now
  if (const int WENT = way_of(X - S.LAST_X, Y - S.LAST_Y); S.ARROW >= 0 && WENT >= 0) S.TURNED = (WENT - S.ARROW + 4) % 4;
  S.ARROW = -1;
  if (X == S.WANT_X && Y == S.WANT_Y) return false;
  S.STILL = X == S.LAST_X && Y == S.LAST_Y ? S.STILL + 1 : 0;
  S.LAST_X = X;
  S.LAST_Y = Y;
  if (++S.MOVES > 80) {
    S.MOVES = 0;
    press(PAD_BUTTON_B, 10);
    return true;
  }
  // nothing moves: at the edge of the map with the turn taken wrong, so the next arrow round is tried
  if (S.STILL > 1) S.TURNED = (S.TURNED + 1) % 4;
  // the move a unit has left after an action keeps the cursor on the tiles in reach and cannot be cancelled
  if (S.STILL > 5) {
    S.STILL = 0;
    if (chance(25)) press(PAD_BUTTON_A, 16);
    else press(static_cast<u16>(1u << below(4)), 4);
    return true;
  }
  S.ARROW = (way_of(X != S.WANT_X ? S.WANT_X - X : 0, X != S.WANT_X ? 0 : S.WANT_Y - Y) - S.TURNED + 4) % 4;
  press(ARROWS_ROUND[S.ARROW], 8);
  return true;
}

// the open list menu that takes input, none for windows of other kinds
const MenuProc *open_menu() {
  const MenuProc *FOUND = nullptr;
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START == lbl_8028E460 && !PROC->HOLD) FOUND = PROC_VIEW_OF(const MenuProc, PROC);
  }
  return FOUND;
}

// moves the menu cursor to a row and presses a there, one press per call
void to_row(int ROW) {
  const MenuProc *MENU = open_menu();
  if (!MENU || MENU->W.ITEM_COUNT <= 0) {
    press(PAD_BUTTON_A, 14);
    return;
  }
  const int COUNT = MENU->W.ITEM_COUNT;
  if (ROW < 0) ROW += COUNT;
  ROW = std::min(std::max(ROW, 0), COUNT - 1);
  const int AT = MENU->W.CURSOR;
  if (AT == ROW || S.MOVES++ > 40) {
    S.MOVES = 0;
    press(PAD_BUTTON_A, 16);
  } else {
    press(AT < ROW ? PAD_BUTTON_DOWN : PAD_BUTTON_UP, 5);
  }
}

// a unit's commands after its move: the first row is the attack when there is one and the last one waits. a choice that
// leads nowhere is backed out of, then the unit waits
void menu_action() {
  if (S.MENU_STEPS == 0) {
    S.MOVES = 0;
    const int PICK = below(100);
    S.ROW = PICK < 75 ? 0 : PICK < 90 ? below(6) : -1;
    S.PRESSES = 6 + below(10);
  }
  const int STEP = S.MENU_STEPS++;
  if (STEP < 12 && S.ROW != 0 && S.MOVES >= 0) {
    to_row(S.ROW);
    if (S.NOW.BUTTONS == PAD_BUTTON_A) S.ROW = 0;
  } else if (STEP < 12 + S.PRESSES) {
    if (chance(85)) press(PAD_BUTTON_A, 14);
    else press(static_cast<u16>(1u << below(4)), 8);
  } else if (STEP < 20 + S.PRESSES) {
    press(PAD_BUTTON_B, 14);
  } else if (STEP < 60) {
    to_row(-1);
  } else {
    S.BURST = 60 + below(200);
    S.MENU_STEPS = 12 + S.PRESSES;
  }
}

constexpr u16 ANY[] = {PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y, PAD_TRIGGER_Z, PAD_BUTTON_START, PAD_BUTTON_A,
                       PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT, PAD_TRIGGER_L, PAD_TRIGGER_R};

// the screen fades, is black, or something of the map went a moment ago
bool map_goes() {
  return (GONE_AT && S.POLLS - GONE_AT < 12) || (FadeGetFlags() | ForceFadeGetFlags()) & (FADE_RUNNING | FADE_IS_BLACK);
}

// the press of FEPOR_TEST_EDGE, false when it is not its turn
bool edge_press() {
  static const char *const FIRST = std::getenv("FEPOR_TEST_EDGE");
  if (!FIRST || !*FIRST || !map_goes()) return false;
  // the lesson run only inside a lesson and on its way out
  if (S.KIND == Kind::LESSONS && !ProcFindByName("E_TutEvent")) return false;
  static const unsigned int N = std::atoi(FIRST);
  constexpr unsigned int COUNT = std::size(ANY);
  if (N < COUNT) press(ANY[(S.POLLS + N) % COUNT], 0);
  else press(S.POLLS % 2 ? ANY[(S.POLLS / 2 + N) % COUNT] : 0, 0);
  return true;
}

// quick play on the map, see FEPOR_MONKEY_RAPID
void rapid_map_action(bool FRONT_END) {
  static constexpr u16 ARROWS[] = {PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT};
  if (FRONT_END) return random_action(true);
  if (map_goes()) return press(ANY[below(std::size(ANY))], below(3));
  const Proc802B0BB8 *PHASE = proc_named("E_BMapPlph");
  const int LOOP = PHASE ? script_loop(PHASE) : -1;
  const int GAP = 1 + below(8);
  const int PICK = below(100);
  const u16 ARROW = ARROWS[below(4)];
  if (PHASE && !PHASE->HOLD && LOOP == LOOP_CURSOR) {
    S.ROW = -2;
    press(PICK < 30 ? PAD_BUTTON_X : PICK < 62 ? PAD_BUTTON_A : PICK < 70 ? ARROW : PICK < 77 ? PAD_BUTTON_Y : PICK < 83 ? PAD_BUTTON_B :
          PICK < 93 ? PAD_TRIGGER_Z : PAD_BUTTON_START, GAP);
  } else if (PHASE && !PHASE->HOLD && LOOP == LOOP_TILE) {
    press(PICK < 50 ? ARROW : PICK < 82 ? PAD_BUTTON_A : PICK < 90 ? PAD_BUTTON_B : PICK < 95 ? PAD_BUTTON_X : PAD_BUTTON_Y, GAP, 1 + below(4));
  } else if (const MenuProc *MENU = PHASE && LOOP == LOOP_MAP_MENU ? open_menu() : nullptr; MENU && PICK < 90) {
    // one row of the map menu, the last one ends the turn
    if (S.ROW < 0 || S.ROW >= MENU->W.ITEM_COUNT) S.ROW = below(std::max<int>(MENU->W.ITEM_COUNT, 1));
    if (MENU->W.CURSOR == S.ROW) press(PAD_BUTTON_A, GAP);
    else press(MENU->W.CURSOR < S.ROW ? PAD_BUTTON_DOWN : PAD_BUTTON_UP, 2 + below(4));
  } else {
    press(PICK < 45 ? PAD_BUTTON_A : PICK < 70 ? ARROW : PICK < 83 ? PAD_BUTTON_B : PICK < 90 ? PAD_BUTTON_START : ANY[below(std::size(ANY))], GAP);
  }
}

// a base or the preparation screen: look around for a while, then leave. b asks to leave a base, start the preparations
void menus_action() {
  if (S.POLLS % 2400 < 1500) {
    random_action(false);
    return;
  }
  const int PICK = below(100);
  press(PICK < 40 ? PAD_BUTTON_B : PICK < 60 ? PAD_BUTTON_START : PAD_BUTTON_A, 12 + below(16));
}

void bot_action(bool FRONT_END) {
  const Proc802B0BB8 *PHASE = proc_named("E_BMapPlph");
  if (!PHASE) {
    S.PLACE = 0;
    if (FRONT_END) {
      random_action(true);
    } else if (proc_named("E_BMapMain") == nullptr) {
      menus_action();
    } else {
      // the other side's turn, a battle or an event. start skips most of them
      press(chance(60) ? PAD_BUTTON_A : PAD_BUTTON_START, 6 + below(8));
    }
    return;
  }
  const int LOOP = script_loop(PHASE);
  const int BEFORE = S.PLACE;
  S.PLACE = LOOP;
  if (LOOP == LOOP_MAP_MENU && PHASE->HOLD) {
    // the map menu, whose last row ends the turn
    if (S.MAP_STEPS++ > 30) {
      S.MAP_STEPS = 0;
      press(PAD_BUTTON_B, 14);
    } else {
      to_row(-1);
    }
    return;
  }
  if (LOOP == LOOP_CURSOR && !PHASE->HOLD) {
    S.MENU_STEPS = S.MAP_STEPS = 0;
    S.IDLE_STEPS++;
    if (UnitGetNextReady(nullptr) == nullptr || S.IDLE_STEPS > 60 || chance(1)) {
      // end the turn from the map menu
      S.IDLE_STEPS = 0;
      press(PAD_TRIGGER_Z, 40);
      return;
    }
    // x moves the cursor to the next unit that can act
    const int SKIPS = chance(30) ? 1 + below(4) : 1;
    for (int i = 0; i < SKIPS; ++i) S.QUEUE.push_back({PAD_BUTTON_X, 12});
    S.QUEUE.push_back({PAD_BUTTON_A, 12});
    return;
  }
  if (LOOP == LOOP_TILE && !PHASE->HOLD) {
    S.IDLE_STEPS = 0;
    if (BEFORE != LOOP_TILE) choose_tile();
    if (!step_cursor()) {
      press(PAD_BUTTON_A, 16);
      // a refused tile is chosen again
      S.PLACE = 0;
    }
    return;
  }
  menu_action();
}

void print_processes();

const VmMod *loaded_script() {
  for (VmMod *SCRIPT = lbl_80375430; SCRIPT; SCRIPT = PORT_PTR(VmMod, SCRIPT->next)) {
    if (S.SCRIPT == SCRIPT->name) return SCRIPT;
  }
  return nullptr;
}

const char *event_text(const VmMod *SCRIPT, int OFFSET) {
  return OFFSET > 0 ? static_cast<const char *>(port_ptr32(SCRIPT->STRINGS + OFFSET)) : "";
}

Unit802BB9C4 *unit_or(const char *PID, Unit802BB9C4 *OTHER) {
  Unit802BB9C4 *UNIT = *PID ? UnitGetByPID(PID) : nullptr;
  return UNIT ? UNIT : OTHER;
}

// what the game sets before an event of this kind: who does it, to whom and where
void set_event_place(const VmMod *SCRIPT, const VmFunc *EVENT) {
  Unit802BB9C4 *IKE = UnitGetByPID("PID_IKE");
  Unit802BB9C4 *ENEMY = nullptr;
  for (Unit802BB9C4 &U : lbl_802BB9C4) {
    if (!on_map(U)) continue;
    if (!IKE && U.GROUP->FACTION == 0) IKE = &U;
    if (!ENEMY && U.GROUP->FACTION == 1) ENEMY = &U;
  }
  lbl_802F99A8.UNIT = IKE;
  lbl_802F99A8.TARGET = ENEMY;
  switch (EVENT->KIND) {
  case EVENT_AREA:
  case EVENT_POKE:
    lbl_80329FC0.X = EVENT->ARG[0];
    lbl_80329FC0.Y = EVENT->ARG[1];
    break;
  case EVENT_TALK:
  case EVENT_BOSS_TALK:
    lbl_802F99A8.UNIT = unit_or(event_text(SCRIPT, EVENT->ARG[0]), IKE);
    lbl_802F99A8.TARGET = unit_or(event_text(SCRIPT, EVENT->ARG[1]), ENEMY);
    break;
  case EVENT_DIE:
  case EVENT_LOCAL_DIE:
    lbl_802F99A8.TARGET = unit_or(event_text(SCRIPT, EVENT->ARG[0]), ENEMY);
    break;
  }
  // the last battle, which an event asks who fell
  if (lbl_802F99A8.UNIT && lbl_802F99A8.TARGET) {
    lbl_8033AEAC.flagsS = 0;
    lbl_8033AEAC.sides[0].unit = *lbl_802F99A8.UNIT;
    lbl_8033AEAC.sides[1].unit = *lbl_802F99A8.TARGET;
    if (EVENT->KIND == EVENT_DIE || EVENT->KIND == EVENT_LOCAL_DIE) lbl_8033AEAC.sides[1].unit.HP = 0;
  }
}

// one press on the way out of the base or the preparations. their scripts say where they are, false when neither is open
bool leave_screen() {
  constexpr int BASE_ASKS_TO_LEAVE = 12;
  // b asks to leave a base and a says yes to that, b also closes the screen another press has opened
  if (const Proc802B0BB8 *BASE = proc_named("BasesProc")) {
    press(script_loop(BASE, 1) == BASE_ASKS_TO_LEAVE ? PAD_BUTTON_A : PAD_BUTTON_B, 40);
    return true;
  }
  // start in the preparations asks to begin
  if (const Proc802B0BB8 *SALLY = proc_named("BMapSallyProc")) {
    const int AT = script_loop(SALLY, 1);
    press(AT == SALLY_AT_BEGIN || AT == SALLY_AT_BEGIN + 1 ? PAD_BUTTON_A : AT >= SALLY_AT_OUTFIT ? PAD_BUTTON_B : PAD_BUTTON_START, 40);
    return true;
  }
  return false;
}

// one decision of the event run: starts the next event once the map waits for the player, else answers what the last one shows
void event_action() {
  Proc802B0BB8 *PHASE = ProcFind(lbl_8028E9E8);
  const bool RUNS = ProcFindByName("E_Event") != nullptr || ProcFindByName("E_Talk") != nullptr;
  // a message that pauses goes on when its script says so. the ones that are opened without their script need that from here
  if (!S.TALKS.empty() && S.EVENT > 0 && ProcFindByName("E_Talk") && ProcFindByName("E_Event") == nullptr && (TALK_STATE[0] & TALK_HELD)) {
    TalkResume();
    return press(0, 4);
  }
  // a lesson hands the map over in the middle of its event
  if (PHASE && !PHASE->HOLD && !RUNS && !(lbl_803753B0 & EVENT_SUSPENDED) && script_loop(PHASE) == LOOP_CURSOR) {
    S.RAN = 0;
    // the panels leave the map as before a unit acts, and the cursor goes to an empty tile
    if (++S.IDLE == 1) {
      MapWindowsSlideOut();
      const int AT_X = static_cast<int>(lbl_8033A708.GRID_X), AT_Y = static_cast<int>(lbl_8033A708.GRID_Y);
      int BEST = 1 << 20, TO_X = AT_X, TO_Y = AT_Y;
      for (int Y = lbl_802D49F8.MIN_Y; Y < lbl_802D49F8.MAX_Y; ++Y) {
        for (int X = lbl_802D49F8.MIN_X; X < lbl_802D49F8.MAX_X; ++X) {
          const int AWAY = std::abs(X - AT_X) + std::abs(Y - AT_Y);
          if (AWAY < BEST && !unit_at(X, Y)) BEST = AWAY, TO_X = X, TO_Y = Y;
        }
      }
      if (BEST) BMSetCursor(&lbl_8033A708, static_cast<f32>(TO_X), static_cast<f32>(TO_Y));
    }
    if (S.IDLE < 10) return press(0, 5);
    S.IDLE = 0;
#if defined(__linux__) && defined(FEPOR_SANITIZE)
    if (S.FLIPS) {
      port_vm_flip_branches(0);
      const int REACHED = port_vm_reached();
      if (S.TRIES > 0 && S.TRIES < 8 && REACHED != S.REACHED) S.EVENT--;
      else S.TRIES = 0;
      S.REACHED = REACHED;
    }
#endif
    while (S.EVENT < static_cast<int>(S.TALKS.size()) && S.EVENT <= S.LAST_EVENT) {
      char *KEY = S.TALKS[S.EVENT++].data();
      // the shops bring the stage their keepers speak on
      if (IdentFind(KEY) == nullptr || std::strncmp(KEY, "MESS_", 5) == 0) continue;
      // some show the unit that visits a house or fights
      if (lbl_802F99A8.UNIT == nullptr) lbl_802F99A8.UNIT = unit_or("PID_IKE", UnitGetNextReady(nullptr));
      std::printf("fepor: event run talk %d kind 0 %s\n", S.EVENT - 1, KEY);
      std::fflush(stdout);
      TalkOpen(KEY, PHASE);
      return press(0, 4);
    }
    const VmMod *SCRIPT = loaded_script();
    while (SCRIPT && S.EVENT <= S.LAST_EVENT) {
      VmFunc *EVENT = PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[S.EVENT]);
      if (!EVENT) break;
      const int NUMBER = S.EVENT++;
      // the ones with arguments are called by others. the functions of no kind belong to the start and the end of a chapter or to other
      // events, and the result screen and the base run the last three kinds
      const bool IN_BASE = EVENT->KIND == EVENT_YELL || EVENT->KIND == EVENT_BASE_TALK;
      const bool ELSEWHERE = EVENT->KIND == 0 || EVENT->KIND == EVENT_COMPLETE || EVENT->KIND == EVENT_GAMEOVER || EVENT->KIND == EVENT_ACHIEVE;
      if (EVENT->nargs > 0 || (S.BASE ? !IN_BASE : ELSEWHERE || IN_BASE)) continue;
      // nothing can hurt a unit with mantle, and the last words of the one in chapter 11 are not on the disc
      if (EVENT->KIND == EVENT_LOCAL_DIE) {
        Unit802BB9C4 *FALLEN = unit_or(event_text(SCRIPT, EVENT->ARG[0]), nullptr);
        if (FALLEN && UnitTstSkill(FALLEN->SKILLS, SID_GODDESSBLESS)) continue;
      }
      std::printf("fepor: event run %s %d kind %u\n", SCRIPT->name, NUMBER, unsigned(EVENT->KIND));
      std::fflush(stdout);
      set_event_place(SCRIPT, EVENT);
      PROC_VIEW_OF(EventRunProc, ProcStartBlocking(lbl_80297490, PHASE))->W.FUNCTION = EVENT;
      lbl_803753B0 &= ~EVENT_SKIPPED;
      if (S.SKIPS) S.QUEUE.push_back({PAD_BUTTON_START, 30});
#if defined(__linux__) && defined(FEPOR_SANITIZE)
      if (S.FLIPS) {
        S.TRIES++;
        port_vm_flip_branches(1);
      }
#endif
      return press(0, 4);
    }
    MapWindowsSlideIn();
    S.EVENTS_OVER = true;
    // the simple player goes on with what the events left when it is asked for too
    if (const char *BOT = std::getenv("FEPOR_BOT"); BOT && *BOT) {
      S.RNG = std::strtoull(BOT, nullptr, 10) * 2 + 1;
      S.KIND = Kind::BOT;
      return;
    }
    S.KIND = Kind::OFF;
    return;
  }
  S.IDLE = 0;
  // on the way to the first phase nothing is skipped, and the base and the preparations are left at once
  if (!PHASE && !RUNS) {
    if (leave_screen()) return;
  }
  if (!PHASE) return press(PAD_BUTTON_A, 8);
  // an event that waits for something no button gives
  if (++S.RAN == 1500) {
    std::printf("fepor: event run waits after %d\n", S.EVENT - 1);
    print_processes();
  }
  const int PICK = below(100);
  press(PICK < 78 ? PAD_BUTTON_A : PICK < 86 ? PAD_BUTTON_B : static_cast<u16>(1u << below(4)), 4 + below(5));
}

// leaves a lesson at a random moment. true while it has a press of its own to make
bool leave_lesson() {
  static const char *const SEED = std::getenv("FEPOR_TEST_LEAVE");
  static bool SEEDED = false;
  static int WAIT = -1;
  if (!SEED || !*SEED) return false;
  static const bool ONCE = std::strcmp(SEED, "once") == 0;
  static int LEFT = 0;
  if (ONCE && LEFT > 0) return false;
  if (!SEEDED) S.RNG = std::strtoull(SEED, nullptr, 10) * 2 + 1;
  SEEDED = true;
  if (!ProcFindByName("E_TutEvent")) {
    WAIT = -1;
    return false;
  }
  if (ProcFindByName("E_TI")) {
    // the menu of the lesson, a menu of the game may be open below it
    const MenuProc *MENU = nullptr;
    for (unsigned int i = 0; i < 256; ++i) {
      const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
      if (PROC->START == lbl_8028E460 && !PROC->HOLD && PROC->PARENT == ProcFindByName("E_TI")) MENU = PROC_VIEW_OF(const MenuProc, PROC);
    }
    if (!MENU || MENU->W.ITEM_COUNT != 3) {
      press(0, 4);
      return true;
    }
    // the rows are go on, quit and replay
    static int WANTED = 1;
    if (MENU->W.CURSOR == 0) WANTED = !ONCE && chance(40) ? 2 : 1;
    // the press may have ended the last talk of the event, then the lesson goes on and the next event is tried
    if (ONCE && (!ProcFindByName("E_Event") || lbl_8032A080.sp == lbl_8032A080.base)) WANTED = 0;
    if (MENU->W.CURSOR != WANTED) {
      press(PAD_BUTTON_DOWN, 8);
      return true;
    }
    if (WANTED == 0) {
      WAIT = -1;
      press(PAD_BUTTON_A, 60);
      return true;
    }
    std::printf("fepor: lesson left with %s, event %s talk %s\n", WANTED == 1 ? "quit" : "replay", ProcFindByName("E_Event") ? "yes" : "no",
                ProcFindByName("E_Talk") ? "yes" : "no");
    std::fflush(stdout);
    WAIT = -1;
    LEFT++;
    if (ONCE && S.KIND == Kind::LESSONS) S.EVENT = 0;
    press(PAD_BUTTON_A, 90);
    return true;
  }
  if (ONCE) {
    // the events of a lesson's map run on the third thread, and only one with words on its stack is left in the middle
    if (!ProcFindByName("E_Event") || !ProcFindByName("E_Talk") || lbl_80375444 != &lbl_8032A080 || !lbl_8032A080.func ||
        lbl_8032A080.sp == lbl_8032A080.base) {
      WAIT = -1;
      return false;
    }
    // not a press that ends the talk, and not in its last line
    if (++WAIT < 4) {
      press(0, 8);
      return true;
    }
    press(PAD_BUTTON_START, 12);
    return true;
  }
  if (WAIT < 0) WAIT = 5 + below(below(2) ? 25 : 90);
  if (--WAIT > 0) return false;
  WAIT = 0;
  // a map event that runs is what a lesson can leave behind, so most tries wait for one
  static int PATIENCE = 0;
  if (!ProcFindByName("E_Event") && PATIENCE < 60 && (PATIENCE > 0 || chance(60))) {
    PATIENCE++;
    return false;
  }
  if (PATIENCE > 0 && PATIENCE < 60 && chance(70)) return false;
  PATIENCE = 0;
  press(PAD_BUTTON_START, 12);
  return true;
}

// one decision of the lesson run
void lesson_action() {
  if (leave_lesson()) return;
  Proc802B0BB8 *GUIDE = ProcFind(TUTORIAL_SCRIPT);
  Proc802B0BB8 *PHASE = ProcFind(lbl_8028E9E8);
  if (!(lbl_803753B0 & EVENT_SUSPENDED) && !GUIDE && PHASE && !PHASE->HOLD && script_loop(PHASE) == LOOP_CURSOR) {
    if (++S.IDLE < 10) return press(0, 6);
    S.IDLE = 0;
    if (S.EVENT < 0) {
      S.EVENTS_OVER = true;
      S.KIND = Kind::OFF;
      return;
    }
    for (int i = 1; i < 64; ++i) SkillSetAdd(reinterpret_cast<u32 *>(lbl_8033A708.LESSONS_LISTED), static_cast<u8>(i));
    TutorialOpen(reinterpret_cast<sptr>(PHASE));
    return press(0, 60);
  }
  // the menu waits for a button in its first loop. a function that runs on every tick leaves the script behind its command
  if (GUIDE && !GUIDE->HOLD && !(lbl_803753B0 & EVENT_SUSPENDED) && script_loop(GUIDE, 1) == 1) {
    if (++S.IDLE < 4) return press(0, 10);
    S.IDLE = 0;
    TutorialMenuProc *MENU = PROC_VIEW_OF(TutorialMenuProc, GUIDE);
    const int COUNT = static_cast<int>(MENU->W.ENTRIES.COUNT);
    if (S.EVENT < 0 || S.EVENT >= COUNT) {
      S.EVENT = -1;
      return press(PAD_BUTTON_B, 60);
    }
    MENU->W.ROW = static_cast<s8>(S.EVENT);
    std::printf("fepor: event run lesson %d kind 0 of %d\n", S.EVENT++, COUNT);
    std::fflush(stdout);
    ProcGoto(GUIDE, 2);
    return press(0, 60);
  }
  S.IDLE = 0;
  // the question at the end of a lesson: again is its first row
  static const bool AGAIN = std::getenv("FEPOR_TEST_AGAIN") != nullptr;
  static int ASKED = -1;
  if (const MenuProc *MENU = AGAIN && ProcFindByName("E_TutEvent") && !(lbl_803753B0 & EVENT_SUSPENDED) ? open_menu() : nullptr; MENU && MENU->W.ITEM_COUNT == 2) {
    const int ROW = ASKED == S.EVENT ? 1 : 0;
    // the two stand side by side
    press(MENU->W.CURSOR == ROW ? PAD_BUTTON_A : ROW ? PAD_BUTTON_RIGHT : PAD_BUTTON_LEFT, 8);
    if (S.NOW.BUTTONS == PAD_BUTTON_A) ASKED = S.EVENT;
    return;
  }
  // b leaves a screen that a press of FEPOR_TEST_EDGE has opened
  press(!(lbl_803753B0 & EVENT_SUSPENDED) && PHASE && !ProcFindByName("E_TutEvent") && !ProcFindByName("E_Event") && chance(70) ? PAD_BUTTON_B : PAD_BUTTON_A,
        10 + below(20));
}

// the goal of the chapter, or of the part of chapter 18 that is played (SAVE_PLACE is 0, 5, 6 and 7 there)
const VmFunc *goal_event(const VmMod **SCRIPT_OUT) {
  char NAME[16];
  std::snprintf(NAME, sizeof NAME, "C%02u.cmb", unsigned(lbl_8033A708.CHAPTER));
  S.SCRIPT = NAME;
  const VmMod *SCRIPT = loaded_script();
  *SCRIPT_OUT = SCRIPT;
  if (!SCRIPT) return nullptr;
  int SKIP = lbl_8033A708.CHAPTER == 18 && lbl_8033A708.SAVE_PLACE >= 5 ? lbl_8033A708.SAVE_PLACE - 4 : 0;
  for (int i = 0;; ++i) {
    const VmFunc *EVENT = PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[i]);
    if (!EVENT) return nullptr;
    if (EVENT->KIND == EVENT_COMPLETE && SKIP-- == 0) return EVENT;
  }
}

// the units FEPOR_TEST_DEAD names have no hit points left
void lose_units() {
  const char *const NAMES = std::getenv("FEPOR_TEST_DEAD");
  if (!NAMES || !*NAMES) return;
  const bool RANDOM = std::strncmp(NAMES, "random:", 7) == 0;
  static u32 STATE = RANDOM ? static_cast<u32>(std::atoi(NAMES + 7)) * 2654435761u + 1 : 0;
  const std::string LIST = std::string(":") + NAMES + ":";
  Unit802BB9C4 *NEXT;
  if (!RANDOM) {
    // one that comes later in the chapter is here already
    for (size_t AT = 0, END; AT < std::strlen(NAMES); AT = END + 1) {
      END = std::min(LIST.find(':', AT + 1) - 1, std::strlen(NAMES));
      Unit802BB9C4 *UNIT = UnitGetByPID(LIST.substr(AT + 1, END - AT).c_str());
      if (UNIT && UNIT->GROUP->FACTION != FACTION_PLAYER) UnitTransferToForce(UNIT, FACTION_PLAYER);
    }
  }
  for (Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    const std::string PID = UNIT->PERSON->PID;
    if (PID == "PID_IKE") continue;
    if (RANDOM) {
      STATE = STATE * 1664525u + 1013904223u;
      if ((STATE >> 8) % 10 >= 4) continue;
    } else if (LIST.find(":" + PID + ":") == std::string::npos) {
      continue;
    }
    std::printf("fepor: event run %s falls\n", PID.c_str());
    UnitSetHP(UNIT, 0);
    UnitBury(UNIT);
  }
  MapUpdateUnits(&lbl_802D49F8);
}

// one decision of the run that wins every chapter
void win_action() {
  if (leave_lesson()) return;
  Proc802B0BB8 *PHASE = ProcFind(lbl_8028E9E8);
  // a lesson has a map and a player's phase of its own, there is nothing to win
  if (PHASE && !PHASE->HOLD && script_loop(PHASE) == LOOP_CURSOR && ProcFindByName("E_Event") == nullptr && !(lbl_803753B0 & EVENT_SUSPENDED)) {
    if (++S.IDLE < 10) return press(0, 6);
    S.IDLE = 0;
    const VmMod *SCRIPT = nullptr;
    const VmFunc *GOAL = S.EVENT > 0 ? goal_event(&SCRIPT) : nullptr;
    if (!GOAL) {
      S.EVENTS_OVER = true;
      S.KIND = Kind::OFF;
      return;
    }
    S.EVENT--;
    std::printf("fepor: event run win %u kind 1 part %u, %d to go\n", unsigned(lbl_8033A708.CHAPTER), unsigned(lbl_8033A708.SAVE_PLACE), S.EVENT);
    std::fflush(stdout);
    lose_units();
    EventFlagSet(&lbl_8033A708.EVENT_FLAGS, event_text(SCRIPT, GOAL->ARG[0]));
    press(PAD_TRIGGER_Z, 40);
    return;
  }
  S.IDLE = 0;
  // the map menu's last row ends the turn
  if (PHASE && open_menu() && script_loop(PHASE) == LOOP_MAP_MENU) return to_row(-1);
  if (!PHASE && proc_named("E_Event") == nullptr && proc_named("E_Talk") == nullptr) {
    if (leave_screen()) return;
  }
  static const bool SKIPS = std::getenv("FEPOR_TEST_SKIP") != nullptr;
  if (SKIPS && proc_named("E_Event") && chance(50)) return press(PAD_BUTTON_START, 20);
  // a save starts on no
  const int PICK = below(100);
  press(PICK < 80 ? PAD_BUTTON_A : PICK < 95 ? PAD_BUTTON_LEFT : PAD_BUTTON_START, 10);
}

// the row has been picked
constexpr int NO_ROW = -100;

// one decision of the command run
void command_action() {
  const Proc802B0BB8 *PHASE = ProcFind(lbl_8028E9E8);
  if (S.ROW != NO_ROW && PHASE) {
    // the cursor goes to its unit first
    if (S.IDLE < 12) {
      if (const char *PID = std::getenv("FEPOR_TEST_CARRY"); PID && S.IDLE == 8) {
        const Unit802BB9C4 *CARRIER = unit_at(static_cast<int>(lbl_8033A708.GRID_X), static_cast<int>(lbl_8033A708.GRID_Y));
        const Unit802BB9C4 *PASSENGER = UnitGetByPID(PID);
        if (CARRIER && PASSENGER) vm_UnitPairup(CARRIER->ID, PASSENGER->ID);
        vm_MapUpdate();
      }
      S.IDLE++;
      return press(0, 20);
    }
    const MenuProc *MENU = open_menu();
    if (!MENU) return press(S.ROW < 0 ? PAD_TRIGGER_Z : PAD_BUTTON_A, 24);
    if (S.ROW >= MENU->W.ITEM_COUNT) {
      std::printf("fepor: command row %d is not there, the menu has %d\n", S.ROW, int(MENU->W.ITEM_COUNT));
      S.EVENTS_OVER = true;
      S.KIND = Kind::OFF;
      return;
    }
    static const char *const HELP = std::getenv("FEPOR_TEST_HELP");
    if (HELP && S.PLACE < MENU->W.ITEM_COUNT) {
      if (MENU->W.CURSOR != S.PLACE) return press(PAD_BUTTON_DOWN, 8);
      S.PLACE++;
      S.QUEUE = {{PAD_BUTTON_Y, 20}, {PAD_BUTTON_B, 12}};
      return press_queued();
    }
    to_row(S.ROW);
    if (S.NOW.BUTTONS == PAD_BUTTON_A) {
      std::printf("fepor: command row %d of %d", S.ROW, int(MENU->W.ITEM_COUNT));
      for (int i = 0; i < MENU->W.ITEM_COUNT; ++i) {
        // the class of each entry, by its table
        char NAME[128];
        fepor_symbol_name(*reinterpret_cast<void *const *>(PROC_VIEW_OF(const MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))->W.MODEL), NAME, sizeof NAME);
        std::printf(" %s", std::strncmp(NAME, "vtable for ", 11) == 0 ? NAME + 11 : NAME);
      }
      if (const Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT)
        std::printf(" by %s in %s skills %08x %08x %08x %08x", UNIT->PERSON->PID, UNIT->CLASS->JID, UNIT->SKILLS[0], UNIT->SKILLS[1], UNIT->SKILLS[2], UNIT->SKILLS[3]);
      std::printf("\n");
      S.ROW = NO_ROW;
      S.IDLE = 0;
    }
    return;
  }
  // a question starts on no
  static const bool SAYS_YES = std::getenv("FEPOR_TEST_YES") != nullptr;
  if (const MenuProc *ASKED = SAYS_YES ? open_menu() : nullptr; ASKED && ASKED->W.ITEM_COUNT == 2 && ++S.RAN < 600) return to_row(0);
  const bool WAITS = PHASE && !PHASE->HOLD && script_loop(PHASE) == LOOP_CURSOR;
  S.IDLE = WAITS ? S.IDLE + 1 : 0;
  if (S.IDLE > 10 || ++S.RAN > 600) {
    std::printf("fepor: command run %s\n", S.IDLE > 10 ? "over" : "waits");
    if (S.IDLE <= 10) print_processes();
    S.EVENTS_OVER = true;
    S.KIND = Kind::OFF;
    return;
  }
  if (WAITS) return press(0, 6);
  const int PICK = below(100);
  press(PICK < 75 ? PAD_BUTTON_A : static_cast<u16>(1u << below(4)), 14);
}

u64 mix(u64 HASH, u64 VALUE) { return (HASH ^ VALUE) * 1099511628211ull; }

// the army and the map, without the processes
u64 army_hash(u64 H = 14695981039346656037ull) {
  H = mix(H, lbl_8033A708.CHAPTER);
  H = mix(H, static_cast<u16>(lbl_8033A708.TURN));
  H = mix(H, lbl_8033A708.PHASE);
  H = mix(H, static_cast<u32>(lbl_8033A708.GOLD));
  H = mix(H, static_cast<u32>(lbl_8033A708.BEXP));
  H = mix(H, static_cast<u64>(static_cast<s64>(lbl_8033A708.GRID_X * 16.0f)));
  H = mix(H, static_cast<u64>(static_cast<s64>(lbl_8033A708.GRID_Y * 16.0f)));
  for (const Unit802BB9C4 &U : lbl_802BB9C4) {
    if (!U.PERSON) continue;
    H = mix(H, U.PERSON->INDEX);
    H = mix(H, static_cast<u8>(U.HP) | static_cast<u64>(U.UX) << 8 | static_cast<u64>(U.UY) << 16 | static_cast<u64>(U.LEVEL) << 24 |
      static_cast<u64>(U.FLAGS) << 32);
    H = mix(H, U.EXP);
    for (const ItemSlot &I : U.ITEMS) H = mix(H, I.ITEM ? I.ITEM->uidx * 256u + I.USES : 0u);
  }
  return H;
}

u64 state_hash() {
  u64 H = 14695981039346656037ull;
  for (int i = 0; i < 3; ++i) H = mix(H, static_cast<u64>(lbl_803753F0[i]));
  H = army_hash(H);
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START) H = mix(H, i * 65536u + static_cast<u64>(PROC->PC - PROC->START));
  }
  return H;
}

// the picture a movie shows, 0 while none is open. a movie that hangs keeps its number
s32 movie_picture() { return THPActivePlayer.open ? THPActivePlayer.curVideoNumber + 1 : 0; }

void print_processes() {
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START) continue;
    // the process it was started in, -1 for one of a list of its own
    const int PARENT = reinterpret_cast<uptr>(PROC->PARENT) < 8 ? -1 : static_cast<int>(PROC->PARENT - ProcByNumber(0));
    std::printf("fepor: fz1   proc %u %s at %d hold %u in %d\n", i, PROC->NAME ? PROC->NAME : "-",
                static_cast<int>(PROC->PC - PROC->START), unsigned(PROC->HOLD), PARENT);
  }
}

// what is alive while the game waits for the player, see FEPOR_TEST_LEFTOVERS. the heads of the heap's blocks are poisoned for the game
#if defined(__linux__) && defined(FEPOR_SANITIZE)
__attribute__((no_sanitize("address")))
#endif
void print_leftovers(unsigned int FRAME) {
  static const char *const ON = std::getenv("FEPOR_TEST_LEFTOVERS");
  static int WAITED = 0;
  if (!ON || *ON != '1') return;
  const Proc802B0BB8 *PHASE = proc_named("E_BMapPlph");
  const bool MAP = PHASE && !PHASE->HOLD && script_loop(PHASE) == LOOP_CURSOR && !(lbl_803753B0 & EVENT_SUSPENDED) && !proc_named("E_TutEvent");
  const bool TITLE = proc_named("E_Title") != nullptr;
  const Proc802B0BB8 *MENU = ProcFind(TUTORIAL_SCRIPT);
  const bool GUIDE = MENU && !MENU->HOLD && !(lbl_803753B0 & EVENT_SUSPENDED) && script_loop(MENU, 1) == 1;
  // the driver goes on with the guide after a few reads
  if (GUIDE) WAITED = WAITED < 0 ? WAITED - 1 : -1;
  else if (WAITED < 0) WAITED = 0;
  if (!GUIDE) WAITED = MAP || TITLE ? WAITED + 1 : 0;
  if (WAITED != 60 && WAITED != -25) return;
  std::map<std::string, int> NAMES;
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START) NAMES[std::string(PROC->NAME ? PROC->NAME : "-") + (PROC->HOLD ? "(held " + std::to_string(PROC->HOLD) + ")" : "")]++;
  }
  std::printf("fepor: alive %s chapter %u frame %u processes", GUIDE ? "guide" : MAP ? "map" : "title", unsigned(lbl_8033A708.CHAPTER), FRAME);
  for (const auto &[NAME, COUNT] : NAMES) std::printf(" %s*%d", NAME.c_str(), COUNT);
  for (const VmThread *THREAD : {&lbl_8032A040, &lbl_8032A060, &lbl_8032A080}) {
    std::printf("%s%d%s", THREAD == &lbl_8032A040 ? " | threads " : ",", THREAD->base ? static_cast<int>(THREAD->sp - THREAD->base) : -1,
                THREAD->func ? "!" : "");
  }
  std::printf(" main %d | scripts", lbl_80375444 == &lbl_8032A040 ? 0 : lbl_80375444 == &lbl_8032A060 ? 1 : 2);
  for (const VmMod *SCRIPT = lbl_80375430; SCRIPT; SCRIPT = PORT_PTR(VmMod, SCRIPT->next)) std::printf(" %s%c", SCRIPT->name, SCRIPT->tag[3]);
  // what a lesson changes for itself and has to put back
  std::printf(" | settings music %d effects %d of %d %d options", int(BGM_VOLUME), int(SFX_VOLUME), int(lbl_8033A708.MUSIC_VOLUME),
              int(lbl_8033A708.EFFECT_VOLUME));
  for (size_t i = 0; i < sizeof(lbl_8033A708.OPT); ++i) std::printf(" %02x", reinterpret_cast<const u8 *>(&lbl_8033A708.OPT)[i]);
  std::printf(" grid %d army %016llx", int(lbl_8033A708.GRID_ALPHA), static_cast<unsigned long long>(army_hash()));
  std::printf(" | flags %x camera held %u | free", unsigned(lbl_803753B0), unsigned(lbl_80375460));
  for (const Heap8032AB88 *HEAP : ARENA_HEAPS) {
    if (!HEAP) continue;
    unsigned int FREE = 0;
    int USED = 0;
    for (const Blk8032AB88 *BLOCK = HEAP->free; BLOCK; BLOCK = BLOCK->next) FREE += BLOCK->size;
    for (const Blk8032AB88 *BLOCK = HEAP->used; BLOCK; BLOCK = BLOCK->next) USED++;
    std::printf(" %.12s:%u/%d", HEAP->name, FREE, USED);
  }
  std::printf("\n");
  for (const Heap8032AB88 *HEAP : ARENA_HEAPS) {
    if (HEAP && std::strcmp(HEAP->name, "BMAP_MEM") == 0) fepor_asan_print_owners(HEAP, GUIDE ? "guide" : MAP ? "map" : "title");
  }
  std::fflush(stdout);
}

// scripts pass through odd states, so a rule has to be broken for this many reads in a row
constexpr int RULE_READS = 120;

// rules every state between two player actions keeps
void check_rules() {
  const Proc802B0BB8 *PHASE = proc_named("E_BMapPlph");
  if (!PHASE || script_loop(PHASE) != LOOP_CURSOR || PHASE->HOLD) {
    S.BAD_HP = S.BAD_TILE = 0;
    return;
  }
  const Unit802BB9C4 *HP = nullptr;
  const Unit802BB9C4 *TILE = nullptr;
  for (Unit802BB9C4 &U : lbl_802BB9C4) {
    if (!U.PERSON || !U.GROUP || !U.CLASS || U.GROUP->FACTION > 3) continue;
    // experience 255 is a unit that gains no more
    if (U.HP > UnitGetMaxHP(&U) || U.HP < 0 || U.LEVEL > 20 || (U.EXP > 100 && U.EXP != 0xFF)) HP = &U;
    // 1 has acted, 4 is off the map, a carried unit is linked from its carrier
    if (U.HP <= 0 || (U.FLAGS & 4) || U.X < 0 || U.Y < 0) continue;
    if (U.X >= lbl_802D49F8.W || U.Y >= lbl_802D49F8.H) TILE = &U;
    for (const Unit802BB9C4 &O : lbl_802BB9C4) {
      if (&O <= &U || !O.PERSON || !O.GROUP || O.GROUP->FACTION > 3 || O.HP <= 0 || (O.FLAGS & 4)) continue;
      if (O.X == U.X && O.Y == U.Y && O.LINK != &U && U.LINK != &O) TILE = &U;
    }
  }
  S.BAD_HP = HP ? S.BAD_HP + 1 : 0;
  S.BAD_TILE = TILE ? S.BAD_TILE + 1 : 0;
  const auto REPORT = [](const char *RULE, const Unit802BB9C4 *U) {
    std::printf("fepor: fz1 invariant %s unit %d person %u faction %u hp %d of %d level %u exp %u at %d,%d flags %x\n", RULE,
                static_cast<int>(U - lbl_802BB9C4) + 1, unsigned(U->PERSON->INDEX), unsigned(U->GROUP->FACTION), int(U->HP),
                int(UnitGetMaxHP(const_cast<Unit802BB9C4 *>(U))), unsigned(U->LEVEL), unsigned(U->EXP), int(U->X), int(U->Y), unsigned(U->FLAGS));
  };
  if (S.BAD_HP == RULE_READS) REPORT("stats", HP);
  if (S.BAD_TILE == RULE_READS) REPORT("tile", TILE);
}

// what the map held after the tick before, see FEPOR_TEST_CHANGES
struct Seen {
  int UNITS = 0;
  int ON_MAP = 0;
  const void *MAP = nullptr;
  const Proc802B0BB8 *PHASE = nullptr;
  bool HELD = false;
  int X = -1, Y = -1;
  const Unit802BB9C4 *POINTED = nullptr;
  const Unit802BB9C4 *PICKED = nullptr;
  int ARMY = -1, TURN = -1, CHAPTER = -1;
  bool LESSON = false;
};

void watch_changes(unsigned int FRAME) {
  static const char *const ON = std::getenv("FEPOR_TEST_CHANGES");
  static const char *const RAPID = std::getenv("FEPOR_MONKEY_RAPID");
  static Seen WAS;
  const bool PRINTS = ON && *ON == '1';
  static const bool EDGES = std::getenv("FEPOR_TEST_EDGE") != nullptr;
  if (!PRINTS && !EDGES && !(RAPID && *RAPID == 'm')) return;
  Seen NOW;
  for (const Unit802BB9C4 &U : lbl_802BB9C4) {
    if (!U.PERSON || !U.GROUP || U.GROUP->FACTION > 3) continue;
    NOW.UNITS++;
    if (on_map(U)) NOW.ON_MAP++;
  }
  NOW.MAP = MapGetCurrent();
  NOW.PHASE = ProcFind(lbl_8028E9E8);
  NOW.HELD = NOW.PHASE && NOW.PHASE->HOLD;
  NOW.X = static_cast<int>(lbl_8033A708.GRID_X);
  NOW.Y = static_cast<int>(lbl_8033A708.GRID_Y);
  // a scene can leave the cursor off the map
  NOW.POINTED = NOW.X >= 0 && NOW.Y >= 0 && NOW.X < 64 && NOW.Y < 64 ? unit_at(NOW.X, NOW.Y) : nullptr;
  NOW.PICKED = lbl_802F99A8.UNIT && lbl_802F99A8.UNIT->PERSON ? lbl_802F99A8.UNIT : nullptr;
  NOW.ARMY = lbl_8033A708.PHASE;
  NOW.TURN = lbl_8033A708.TURN;
  NOW.CHAPTER = lbl_8033A708.CHAPTER;
  NOW.LESSON = (lbl_803753B0 & EVENT_SUSPENDED) != 0;
  std::string WHAT;
  if (NOW.UNITS < WAS.UNITS) WHAT += " units";
  if (NOW.ON_MAP < WAS.ON_MAP) WHAT += " tile";
  if (NOW.MAP != WAS.MAP) WHAT += NOW.MAP ? " mapnew" : " mapgone";
  if (NOW.PHASE != WAS.PHASE) WHAT += NOW.PHASE ? " phase" : " phasegone";
  if (NOW.X == WAS.X && NOW.Y == WAS.Y && NOW.POINTED != WAS.POINTED) WHAT += " cursor";
  if (WAS.PICKED && !NOW.PICKED) WHAT += " picked";
  if (NOW.ARMY != WAS.ARMY || NOW.TURN != WAS.TURN) WHAT += " army";
  if (NOW.CHAPTER != WAS.CHAPTER) WHAT += " chapter";
  if (!WHAT.empty()) GONE_AT = S.POLLS;
  // the script of a lesson takes the pad and gives it back, for the question at its end too
  if (NOW.LESSON != WAS.LESSON) WHAT += NOW.LESSON ? " lesson" : " lessongone";
  if (WAS.HELD && NOW.PHASE == WAS.PHASE && !NOW.HELD) WHAT += " free";
  WAS = NOW;
  // the state is that after the tick before
  if (!WHAT.empty() && PRINTS) {
    std::printf("fepor: change %u%s | loop %d army %d units %d pointed %d\n", FRAME - 1, WHAT.c_str(),
                NOW.PHASE ? script_loop(NOW.PHASE) : -1, NOW.ARMY, NOW.UNITS, NOW.POINTED ? static_cast<int>(NOW.POINTED - lbl_802BB9C4) + 1 : 0);
  }
}

// the presses of FEPOR_TEST_PRESS and the read they are for
struct Extra {
  unsigned int FRAME;
  u16 BUTTONS;
};
std::vector<Extra> EXTRAS;
u16 EXTRA_NOW = 0;
int EXTRA_FOR = 0;

void read_extras() {
  static bool READ = false;
  if (READ) return;
  READ = true;
  const char *TEXT = std::getenv("FEPOR_TEST_PRESS");
  while (TEXT && *TEXT) {
    unsigned int FRAME, BUTTONS;
    if (std::sscanf(TEXT, "%u:%x", &FRAME, &BUTTONS) == 2) EXTRAS.push_back({FRAME, static_cast<u16>(BUTTONS)});
    TEXT = std::strchr(TEXT, ',');
    if (TEXT) TEXT++;
  }
  if (const char *COUNT = std::getenv("FEPOR_TEST_PRESS_FOR")) EXTRA_FOR = std::atoi(COUNT);
}

// the presses for this read. after the last one random input shows whether the game still goes on
void take_extras(unsigned int FRAME) {
  read_extras();
  EXTRA_NOW = 0;
  if (EXTRAS.empty()) return;
  for (const Extra &E : EXTRAS) {
    if (E.FRAME != FRAME) continue;
    EXTRA_NOW |= E.BUTTONS;
    std::printf("fepor: extra press %u buttons %x\n", FRAME, unsigned(E.BUTTONS));
    std::fflush(stdout);
  }
  if (!EXTRA_FOR || FRAME < EXTRAS.back().FRAME + 8) return;
  if (FRAME == EXTRAS.back().FRAME + 8) {
    S.KIND = Kind::MONKEY;
    S.BEGUN = true;
    S.RNG = EXTRAS.back().FRAME * 2;
    S.PACE = 3;
    S.LEAVES = false;
    S.HOLD = S.GAP = 0;
    S.QUEUE.clear();
  }
  if (FRAME == EXTRAS.back().FRAME + 8 + static_cast<unsigned int>(EXTRA_FOR)) {
    std::printf("fepor: extra run over\n");
    fepor_request_exit();
  }
}

// the reads without a change after which a run counts as stuck, two minutes. a short run behind a press has less time
unsigned int stuck_reads() { return !EXTRAS.empty() && EXTRA_FOR ? 900 : 6000; }

void watch_state(unsigned int FRAME) {
  check_rules();
  const bool TITLE = proc_named("E_Title") != nullptr;
  if (TITLE && !S.ON_TITLE) {
    S.TITLES++;
    std::printf("fepor: fz1 back on the title at frame %u, %u times\n", FRAME, S.TITLES);
  }
  S.ON_TITLE = TITLE;
  if (S.POLLS % 60 != 0) return;
  const u64 HASH = state_hash();
  const s32 MOVIE = movie_picture();
  if (HASH != S.LAST_HASH || MOVIE != S.LAST_MOVIE) {
    S.LAST_HASH = HASH;
    S.LAST_MOVIE = MOVIE;
    S.CHANGED_AT = S.POLLS;
    S.STUCK = false;
  } else if (!S.STUCK && S.POLLS - S.CHANGED_AT >= stuck_reads()) {
    // the input changed nothing at all
    S.STUCK = true;
    std::printf("fepor: fz1 stuck at frame %u, nothing changed for %u reads\n", FRAME, S.POLLS - S.CHANGED_AT);
    print_processes();
  }
  if (S.POLLS % 3000 == 0) {
    int COUNT[4] = {};
    for (const Unit802BB9C4 &U : lbl_802BB9C4) {
      if (U.PERSON && U.GROUP && U.GROUP->FACTION < 4 && U.HP > 0) COUNT[U.GROUP->FACTION]++;
    }
    std::printf("fepor: fz1 read %u frame %u chapter %u turn %d phase %u units %d %d %d %d gold %d hash %016llx\n", S.POLLS, FRAME,
                unsigned(lbl_8033A708.CHAPTER), int(lbl_8033A708.TURN), unsigned(lbl_8033A708.PHASE), COUNT[0], COUNT[1], COUNT[2],
                COUNT[3], int(lbl_8033A708.GOLD), static_cast<unsigned long long>(HASH));
  }
}

void read_settings() {
  const char *MONKEY = std::getenv("FEPOR_MONKEY");
  const char *BOT = std::getenv("FEPOR_BOT");
  const char *PLAY = std::getenv("FEPOR_MONKEY_PLAY");
  const char *START = std::getenv("FEPOR_MONKEY_START");
  // the same for the runs of a list, which don't queue as a soak does (slots.sh)
  if (!START) START = std::getenv("FEPOR_TEST_START");
  if (PLAY && *PLAY) {
    std::FILE *FILE = std::fopen(PLAY, "r");
    unsigned int FRAME, BUTTONS;
    int V[6];
    while (FILE && std::fscanf(FILE, "%u %x %d %d %d %d %d %d", &FRAME, &BUTTONS, &V[0], &V[1], &V[2], &V[3], &V[4], &V[5]) == 8) {
      TapeRow ROW{FRAME, {}};
      ROW.PAD.BUTTONS = static_cast<u16>(BUTTONS);
      ROW.PAD.SX = static_cast<s8>(V[0]);
      ROW.PAD.SY = static_cast<s8>(V[1]);
      ROW.PAD.CX = static_cast<s8>(V[2]);
      ROW.PAD.CY = static_cast<s8>(V[3]);
      ROW.PAD.L = static_cast<u8>(V[4]);
      ROW.PAD.R = static_cast<u8>(V[5]);
      S.ROWS.push_back(ROW);
    }
    if (FILE) std::fclose(FILE);
    S.KIND = Kind::PLAY;
  } else if (const char *EVENTS = std::getenv("FEPOR_TEST_EVENTS"); EVENTS && *EVENTS) {
    char NAME[32] = "", MORE[8] = "";
    std::sscanf(EVENTS, "%31[^:]:%d:%d:%7s", NAME, &S.EVENT, &S.LAST_EVENT, MORE);
    S.SCRIPT = NAME;
    S.SKIPS = std::strcmp(MORE, "skip") == 0;
    S.FLIPS = std::strcmp(MORE, "branch") == 0;
    S.BASE = std::strcmp(MORE, "base") == 0;
    if (const char *TALKS = std::getenv("FEPOR_TEST_TALKS"); TALKS && *TALKS) {
      char KEY[256];
      std::FILE *FILE = std::fopen(TALKS, "r");
      while (FILE && std::fscanf(FILE, "%255s", KEY) == 1) S.TALKS.emplace_back(KEY);
      if (FILE) std::fclose(FILE);
    }
    S.KIND = Kind::EVENTS;
    S.RNG = 1;
  } else if (const char *WINS = std::getenv("FEPOR_TEST_WIN"); WINS && *WINS) {
    S.EVENT = std::atoi(WINS);
    S.KIND = Kind::WIN;
    S.RNG = 1;
  } else if (const char *LESSONS = std::getenv("FEPOR_TEST_LESSONS"); LESSONS && *LESSONS) {
    S.EVENT = std::atoi(LESSONS);
    S.KIND = Kind::LESSONS;
    S.RNG = 1;
  } else if (const char *COMMAND = std::getenv("FEPOR_TEST_COMMAND"); COMMAND && *COMMAND) {
    S.ROW = std::atoi(COMMAND);
    S.KIND = Kind::COMMAND;
    const char *SEED = std::getenv("FEPOR_TEST_SEED");
    S.RNG = SEED ? std::strtoull(SEED, nullptr, 10) : 1;
  } else if (BOT && *BOT) {
    S.KIND = Kind::BOT;
    S.RNG = std::strtoull(BOT, nullptr, 10) * 2 + 1;
  } else if (MONKEY && *MONKEY) {
    S.KIND = Kind::MONKEY;
    S.RNG = std::strtoull(MONKEY, nullptr, 10) * 2;
  }
  S.START = std::string("|") + (START && *START ? START : "fepor: player phase 1") + "|";
  if (S.KIND != Kind::OFF) {
    S.PACE = 2 + below(12);
    S.LEAVES = below(2) != 0;
    const char *TAPE = std::getenv("FEPOR_MONKEY_TAPE");
    if (TAPE && *TAPE) S.TAPE = std::fopen(TAPE, "w");
  }
}

bool ready() {
  static const bool READ = [] {
    read_settings();
    return true;
  }();
  return READ && S.KIND != Kind::OFF;
}

void decide() {
  if (edge_press()) {
    S.HOLD = 0;
    return;
  }
  if (S.HOLD > 0) {
    S.HOLD--;
    return;
  }
  if (S.GAP > 0) {
    S.GAP--;
    S.NOW = Pad{};
    return;
  }
  // options that speed a battle up while a is held or skip a phase on start need a player who does that
  static const char *const SPEEDUPS = std::getenv("FEPOR_MONKEY_SPEEDUPS");
  if (SPEEDUPS && *SPEEDUPS == '1' && below(50) == 0) {
    if (below(3)) press(PAD_BUTTON_A, 5, 20 + below(300));
    else press(PAD_BUTTON_START, 5 + below(20));
  } else if (!S.QUEUE.empty()) {
    press_queued();
  } else if (proc_named("E_LogV") != nullptr && below(6) == 0) {
    // the log of a conversation closes with b or z only, and nothing goes on while it is open
    S.NOW = Pad{};
    press(PAD_BUTTON_B, 10);
  } else if (S.KIND == Kind::EVENTS) {
    event_action();
  } else if (S.KIND == Kind::COMMAND) {
    command_action();
  } else if (S.KIND == Kind::LESSONS) {
    lesson_action();
  } else if (S.KIND == Kind::WIN) {
    win_action();
  } else {
    const bool FRONT_END = S.ON_TITLE || proc_named("E_FileMenu") != nullptr;
    S.NOW = Pad{};
    if (S.KIND == Kind::MONKEY || S.BURST > 0) {
      S.ARROW = -1;
      // every other seed also leaves the bases it is in
      static const char *const RAPID = std::getenv("FEPOR_MONKEY_RAPID");
      if (RAPID && *RAPID == '1') rapid_action();
      else if (RAPID && *RAPID == 'm') rapid_map_action(FRONT_END);
      else if (S.LEAVES && S.BURST <= 0 && !FRONT_END && proc_named("E_BMapMain") == nullptr) menus_action();
      else random_action(FRONT_END);
      S.BURST = std::max(0, S.BURST - S.HOLD - S.GAP);
    } else {
      if (below(300) == 0) S.BURST = 30 + below(300);
      bot_action(FRONT_END);
      if (!S.QUEUE.empty() && S.HOLD == 0) press_queued();
    }
  }
  if (S.HOLD > 0) S.HOLD--;
}

}

extern "C" void fepor_monkey_milestone(const char *MESSAGE) {
  if (ready() && !S.BEGUN && S.START.find(std::string("|") + MESSAGE + "|") != std::string::npos) {
    S.BEGUN = true;
    std::printf("fepor: fz1 input begins at %s\n", MESSAGE);
  }
}

extern "C" int fepor_events_finished(void) {
  return std::exchange(S.EVENTS_OVER, false);
}

extern "C" int fepor_monkey_poll(unsigned int FRAME) {
  print_leftovers(FRAME);
  watch_changes(FRAME);
  const bool READY = ready();
  take_extras(FRAME);
  if (!READY && S.KIND == Kind::OFF) return 0;
  if (!S.BEGUN) {
    if (S.START.find("|boot|") == std::string::npos) return 0;
    S.BEGUN = true;
  }
  S.POLLS++;
  watch_state(FRAME);
  const Pad BEFORE = S.NOW;
  if (S.KIND == Kind::PLAY) {
    while (S.NEXT < S.ROWS.size() && S.ROWS[S.NEXT].FRAME <= FRAME) S.NOW = S.ROWS[S.NEXT++].PAD;
  } else {
    decide();
  }
  if (S.TAPE && (S.POLLS == 1 || !(S.NOW == BEFORE))) {
    std::fprintf(S.TAPE, "%u %x %d %d %d %d %d %d\n", FRAME, unsigned(S.NOW.BUTTONS), S.NOW.SX, S.NOW.SY, S.NOW.CX, S.NOW.CY, S.NOW.L,
                 S.NOW.R);
    // a crash must not lose the input that led to it
    std::fflush(S.TAPE);
  }
  PADStatus STATUS{};
  STATUS.button = S.NOW.BUTTONS;
  STATUS.stickX = S.NOW.SX;
  STATUS.stickY = S.NOW.SY;
  STATUS.substickX = S.NOW.CX;
  STATUS.substickY = S.NOW.CY;
  STATUS.triggerLeft = S.NOW.L;
  STATUS.triggerRight = S.NOW.R;
  PADSetVirtualStatus(0, &STATUS);
  return 1;
}

extern "C" void fepor_monkey_pad(PADStatus *PAD) {
  PAD->button |= EXTRA_NOW;
}
