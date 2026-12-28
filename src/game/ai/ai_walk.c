#include "m2c/m2c_prelude.h"
#include "game/proto/ai_walk.h"
#include "game/proto/ai_functions.h"
#include "game/ai/cp_put_cursor_script.h"
#include "game/ai/cp_put_cursor_work.h"
#include "game/ai/cp_perform_work.h"
#include "game/proto/proc.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_motion.h"
#include "game/proto/unit_action.h"
#ifndef __MWERKS__
#include "game/proto/unit_tst_skill.h"
#endif
#pragma force_active off

#pragma push
static inline void put_cursor(CpPutCursorProc *CURSOR, s8 X, s8 Y) {
  CURSOR->W.X = X;
  CURSOR->W.Y = Y;
  CURSOR->W.F60 = 0;
  CURSOR->W.TICK = 0;
}

#pragma force_active on
// moves the unit to its tile and shows the cursor on what the action is aimed at, a tile or a unit. most actions need no
// cursor
void AiWalkShowTarget(Proc802B0BB8 *PARENT) {
  G802F99A8 *MIND = &lbl_802F99A8;
  s16 X;
  s16 Y;
  Unit802BB9C4 *TARGET;

  MindPlaceUnit(MIND, MIND->X, MIND->Y);
  switch (lbl_802F99A8.MODE) {
  case MIND_WAIT:
  case MIND_USE:
  case MIND_ESCAPE:
  case MIND_SHOVE:
  case MIND_SMITE:
  case 22:
  case 23:
  case 24:
  case MIND_RESCUE:
  case MIND_DROP:
  case MIND_GIVE:
  case MIND_TAKE:
  case MIND_ROAR:
  case 31:
  case MIND_REINFORCE:
  case MIND_BLESSING:
  case MIND_BOON:
  case MIND_AMBUSHED:
  case MIND_ARRIVE:
  case MIND_LEAVE:
    return;
  case MIND_DESTROY_VILLAGE:
    X = MIND->X;
    Y = MIND->Y - 1;
    break;
  case MIND_OPEN:
  case MIND_OPEN_DOOR:
  case MIND_OPEN_CHEST:
  case MIND_SHOOTER:
  case MIND_PUSH_ROCK:
  case MIND_SHOOTER_TILE:
    X = lbl_802F99A8.STARGET_X;
    Y = lbl_802F99A8.STARGET_Y;
    break;
  case MIND_TALK:
  case MIND_ATTACK:
  case MIND_STAFF:
  case MIND_STEAL:
  case MIND_CHANT:
  case MIND_GAMBLE:
  case MIND_VORTEX:
  case MIND_BREAK:
    TARGET = MIND->TARGET != NULL ? MIND->TARGET : MIND->UNIT;
    X = TARGET->X;
    Y = TARGET->Y;
    break;
  default:
    return;
  }
  put_cursor(PROC_VIEW_OF(CpPutCursorProc, ProcStartBlocking(lbl_80298808, PARENT)), X, Y);
}
#pragma pop

#pragma push
// the inline takes &X and Y by value, so Y loads before the constant
#pragma opt_propagation off
#ifdef __MWERKS__
s32 UnitTstSkill(void *arg0, s32 arg1);
#endif
void MapRouteMakeTo(void *arg0, s8 arg1, s8 arg2);
#ifdef __MWERKS__
void BMSetCursor(void *arg0, f32 farg0, f32 farg1);
#endif
u8 MapRouteStopAtHidden(void *, s8 *, s8 *, s32, void *);

// rule: bytes the unit route buffer starts at S260
#define ROUTE_OF(U) ((u8 *)&(U)->ROUTE)

static inline void fall_into_pitfall(G802F99A8 *MIND, s8 *X, s8 Y) {
  MIND->MODE = MIND_PITFALL;
  MIND->X = *X;
  MIND->Y = Y;
}

#pragma force_active on
// the unit walks to its tile, on the route its behaviour gave it or on the shortest one. a pitfall on the way ends the walk
// and the turn
void AiWalkStart(MapAction80298838Proc *PROC) {
  s8 X;
  s8 Y;
  G802F99A8 *MIND = &lbl_802F99A8;
  Unit802BB9C4 *UNIT;
  s32 FLIES;

  UNIT = MIND->UNIT;
  FLIES = UnitTstSkill(UNIT->SKILLS, SID_FLY);
  X = UNIT->X;
  Y = UNIT->Y;
  if (*ROUTE_OF(UNIT) == STEP_END) {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
    MapRouteMakeTo(&lbl_802D49F8, MIND->X, MIND->Y);
    switch (MapRouteStopAtHidden(&lbl_802D49F8, &X, &Y, FLIES, NULL)) {
    case HIDDEN_PITFALL:
      BMSetCursor(&lbl_8033A708, X, Y);
      fall_into_pitfall(MIND, &X, Y);
      break;
    }
    if (PROC->W.SHOWN != 0) {
      UnitWalkMapRoute(UNIT, PROC_OF(PROC));
    }
  } else {
    switch (MapRouteStopAtHidden(&lbl_802D49F8, &X, &Y, FLIES, ROUTE_OF(UNIT))) {
    case HIDDEN_PITFALL:
      BMSetCursor(&lbl_8033A708, X, Y);
      fall_into_pitfall(MIND, &X, Y);
      break;
    }
    if (PROC->W.SHOWN != 0) {
      UnitWalkOpen(UNIT, ROUTE_OF(UNIT), 0x40, PROC);
    }
  }
}
#pragma pop

#pragma push
#include "game/map/map_look.h"

static inline u8 has_fog(void) {
  return lbl_80375529 == 1 || lbl_80375529 == 2;
}

#pragma force_active on
// puts the cursor on the unit whose move comes next. in fog an enemy's move stays hidden when the player sees neither its
// first nor its last tile
void AiWalkShowUnit(MapAction80298838Proc *PROC) {
  G802F99A8 *MIND = &lbl_802F99A8;
  Map802D49F8 *MAP = &lbl_802D49F8;

  PROC->W.SHOWN = 1;
  if (has_fog() && lbl_8033A708.PHASE == FACTION_ENEMY) {
    s8 Y = MIND->FROM_Y;
    s8 X = MIND->FROM_X;
    if (MAP->SIGHT[X + (Y << 6)] != 0 ||
        MAP->SIGHT[MIND->X + (MIND->Y << 6)] != 0) {
      BMSetCursor(&lbl_8033A708, X, Y);
      return;
    }
    PROC->W.SHOWN = 0;
    if (MIND->MODE == MIND_DESTROY_VILLAGE) {
      BMSetCursor(&lbl_8033A708, MIND->FROM_X, MIND->FROM_Y);
    }
  } else {
    BMSetCursor(&lbl_8033A708, MIND->FROM_X, MIND->FROM_Y);
  }
}
#pragma pop
