// game state block at lbl_8033A708 (size 0x578): chapter, turn, gold, saved options, event flags, cursor
// and camera position. the object gate verifies offset, width and signedness of every field some file
// accesses. names, array extents (LESSONS_LISTED, LESSONS_READ, F94, F98, FB4, LOG, NAME, F545) and the log record layout
// are inferred from the code. option bits with no known meaning are OPT_<letter>
#ifndef GAME_GAME_STATE_H
#define GAME_GAME_STATE_H

#include "game/event/event_flag_table.h"
#include "game/port_bitfield.h"
#include "game/system/game_settings.h"

#define SAVED_ON_MAP 0x80  // in F54

// what wins a chapter, by the word in its message id (BMGetGoalKind)
typedef enum GoalKind {
  GOAL_BOSS,
  GOAL_SEIZE,
  GOAL_ROUT,
  GOAL_DEFEND,
  GOAL_SURVIVE,
  GOAL_ESCAPE,
  GOAL_ARRIVE,
  // two words no chapter uses
  GOAL_7,
  GOAL_UNKNOWN
} GoalKind;

// what the hero can tell an army to do (order_menu.c), named after the messages of unit_action.c. ArmyGetOrderStep has the step of
// a unit's turn for each
typedef enum ArmyOrder {
  // units stay where they are
  ORDER_NOTHING,
  // units act by their own behaviours
  ORDER_ENTRUST,
  // units walk after ike
  ORDER_FOLLOW,
  // units go to the tile the order names
  ORDER_MOVE,
  // units keep out of danger
  ORDER_SAFETY
} ArmyOrder;

// the order of an army and the tile it names, -1 without one
typedef struct Selection800152E8 {
  u8 ORDER, FACTION;
  s8 X, Y;
} Selection800152E8;
PORT_LAYOUT(Selection800152E8Layout, sizeof(Selection800152E8) == 4 &&
  PORT_OFFSET(Selection800152E8, X) == 2 && PORT_OFFSET(Selection800152E8, Y) == 3)

// event log record at 0x3C4, written by BMLogAdd
typedef struct {
  u8 CHAPTER;
  s8 KIND;
  u16 TURN;
  u32 TIME;
} Glb8033A708Log;

typedef struct {
  s16 VARS[8];  // the script variables of vm_BMSetValue and vm_BMGetValue
  u8 CHAPTER;
  u8 PHASE;
  s16 TURN;
  u8 CONTROLLERS[4];  // who plays each army, 1 the player and 2 the game
  s32 GOLD;
  s32 BEXP;  // bonus exp, spent on the exp assign screen
  char GOALS[4][0xC];  // message ids of what wins the chapter, two of them, and of what loses it, two
  u8 F50;
  u8 F51;
  s8 F52;  // F52 and F53 are the cursor tile x and y read back as s8
  s8 F53;
  // what a save carries on with: 1 the base, 5 to 7 the later parts of chapter 18. with SAVED_ON_MAP while the file menu is open
  // over the map
  u8 SAVE_PLACE;
  u8 DEPLOYED;  // 1 once the units of the chapter are on the map, the base can be open before or after that
  u8 F56;
  u8 PLAYTHROUGH;  // 1 the first time
  s64 TIME;  // ticks, divided by bus clock / 4 for seconds
  s64 F60;
  s32 REPO_PROFIT;  // the REPO fields feed the MESS_REPO_* result rows
  s32 REPO_LOSS;
  s16 REPO_EXP;
  s16 REPO_SCORE;
  u32 LESSONS_LISTED[4];  // bit sets, tested with UnitTstSkill and set with SkillSetAdd
  // the second bit set is also read and merged as four words
  union {
    u8 LESSONS_READ[0x10];
    u32 LESSONS_READ_WORDS[4];
  };
  u8 PLAYER_ORDER[4];
  u8 BROTHER_ORDER[4];
  union {
    Glb8033A708Settings SETTINGS;
    struct {
      GLB8033A708_SETTINGS_MEMBERS
    };
  };
  union {
    EventFlagTable EVENT_FLAGS;
    u8 FB4[sizeof(EventFlagTable)];
  };
  s32 F3C0;  // only its address is used, as the argument of RhythmDay
  Glb8033A708Log LOG[0x28];
  char NAME[0x18];
  u8 GAME_ID;
  u8 F51D;
  u8 LAST_CHAPTER;
  u8 PAD51F[5];
  f32 GRID_X;
  f32 GRID_Y;
  f32 PLANE_X;
  f32 PLANE_Y;
  f32 CURSOR_X;
  f32 CURSOR_Y;
  f32 PLANE_Z;
  u8 PAD540[4];
  s8 F544;  // count, then (x, y) pairs at F545
  s8 F545[0x578 - 0x545];
} Glb8033A708;

// layout check, a negative array size is a compile error
#define GLB8033A708_OFF(F) PORT_OFFSET(Glb8033A708, F)
PORT_LAYOUT(Glb8033A708_layout_check,
  (sizeof(Glb8033A708) == 0x578 && GLB8033A708_OFF(CHAPTER) == 0x10 && GLB8033A708_OFF(GOLD) == 0x18 &&
  GLB8033A708_OFF(TIME) == 0x58 && GLB8033A708_OFF(LESSONS_LISTED) == 0x74 && GLB8033A708_OFF(SETTINGS) == 0x9C &&
  GLB8033A708_OFF(FB4) == 0xB4 && GLB8033A708_OFF(F3C0) == 0x3C0 && GLB8033A708_OFF(LOG) == 0x3C4 &&
  GLB8033A708_OFF(NAME) == 0x504 && GLB8033A708_OFF(GRID_X) == 0x524 && GLB8033A708_OFF(PLANE_Z) == 0x53C &&
  GLB8033A708_OFF(F544) == 0x544))

// the button hints at the edge of the map, the F51D of lbl_8033A708. PlayerPhaseSetHints and PlayerPhaseSetMoveHints pick these
typedef enum MapHint {
  HINT_NONE,
  HINT_EMPTY_TILE,
  // no unit under the cursor, while the reach of an enemy is marked
  HINT_EMPTY_TILE_MARKED,
  HINT_OWN_UNIT,
  HINT_ACTED_UNIT,
  HINT_ENEMY,
  HINT_MARKED_ENEMY,
  HINT_BROTHER,
  HINT_THIRD,
  // the player looks for a tile to move to, without and with a unit under the cursor
  HINT_MOVE,
  HINT_MOVE_10,
  HINT_MOVE_ONTO_UNIT,
  // the same for the second move of a unit that has acted
  HINT_MOVE_AGAIN,
  HINT_MOVE_AGAIN_13,
  HINT_MOVE_AGAIN_ONTO_UNIT,
  // the choice of a target was called off, and it is going on
  HINT_15,
  HINT_PICK_TARGET
} MapHint;

PORT_C_BEGIN
extern Glb8033A708 lbl_8033A708;
void BMLogPrint(Glb8033A708Log *LOG);
PORT_C_END

#ifndef __MWERKS__
struct Tbl803754A4;
struct Unit802BB9C4;
PORT_C_BEGIN
struct Tbl803754A4 *BMGetChapterData(const Glb8033A708 *STATE);
void BMSetCursor(Glb8033A708 *STATE, f32 X, f32 Y);
s32 BMGetWorth(Glb8033A708 *STATE);
void BMSetArmyTanto(Glb8033A708 *STATE, u8 INDEX, u8 VALUE);
void BMLogAdd(Glb8033A708Log *LOG, s8 KIND);
void BMSetCursorOnUnit(Glb8033A708 *STATE, const struct Unit802BB9C4 *UNIT);
PORT_C_END
#endif

#endif
