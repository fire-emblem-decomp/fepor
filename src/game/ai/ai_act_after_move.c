#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/steal_target_filters.h"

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

static inline u8 try_to_steal(void *UNIT, s32 X, s32 Y) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  if (UnitTstSkill(((Unit802BB9C4 *)UNIT)->SKILLS, SID_STEAL)) {
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MapFillGrid(MAP, MAP_GRID_CURRENT, -1);
    MAP->TAIL.DIST[X + (Y << 6)] = 0;
    if (AiStealFromReached(UNIT, AiTargetIsEnemy)) {
      return lbl_803353C0.done;
    }
  }
  return 0;
}

// what a unit does from the tile it has moved to on its way: sing, steal or attack. units under orders do nothing more
s32 AiActAfterMove(void *UNIT) {
  s32 X;
  s32 Y;

  if (AiFollowsOrders(UNIT)) {
    return 0;
  }
  X = lbl_802F99A8.X;
  Y = lbl_802F99A8.Y;
  if (AiSingFromTile(UNIT, X, Y)) {
    return 1;
  }
  if (try_to_steal(UNIT, X, Y)) {
    return 1;
  }
  return AiAttackFromTile(UNIT, X, Y) != 0;
}
