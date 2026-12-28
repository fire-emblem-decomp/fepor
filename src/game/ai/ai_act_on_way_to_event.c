#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/steal_target_filters.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif

static inline u8 try_to_steal(Unit802BB9C4 *UNIT, s32 X, s32 Y) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  if (UnitTstSkill(UNIT->SKILLS, SID_STEAL)) {
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MapFillGrid(MAP, MAP_GRID_CURRENT, -1);
    MAP->TAIL.DIST[X + (Y << 6)] = 0;
    if (AiStealFromReached(UNIT, AiTargetIsEnemy)) {
      return lbl_803353C0.done;
    }
  }
  return 0;
}

// AiActAfterMove for a unit on its way to an event, unless it has set that off
u8 AiActOnWayToEvent(Unit802BB9C4 *UNIT, s32 EVENT) {
  G802F99A8 *MIND;
  s32 X;
  s32 Y;

  if (AiFollowsOrders(UNIT)) return 0;
  MIND = &lbl_802F99A8;
  if (EVENT == MIND->MODE) return 0;
  X = MIND->X;
  Y = MIND->Y;
  if (AiSingFromTile(UNIT, X, Y)) return 1;
  if (try_to_steal(UNIT, X, Y)) return 1;
  return AiAttackFromTile(UNIT, X, Y) != 0;
}
