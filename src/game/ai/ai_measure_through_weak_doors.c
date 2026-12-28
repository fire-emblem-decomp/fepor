#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions_apart.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on
#include "game/unit/unit_record.h"
#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
void MapSetTerrainCost(Map802D49F8 *p, s32 i, s8 v);
void MapSetBlockingArmies(Map802D49F8 *arg0, Unit802BB9C4Group *arg1);
void MapMeasureSteps(void *arg0, u8 arg1, u8 arg2, u16 arg3, s32 arg4, s32 arg5);

// the steps from a unit to every tile, through anybody and through doors that can be broken. a LIMIT of -1 is its own
// movement
void AiMeasureThroughWeakDoors(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT) {
  void *MAP = &lbl_802D49F8;
  s32 FLIES_THROUGH = UnitTstSkill(UNIT->SKILLS, SID_FLYTHRU) != 0;
  s32 WALKS_THROUGH = UnitTstSkill(UNIT->SKILLS, SID_WALKTHRU) != 0;
  s32 MOVE;

  MapUseOwnGrid(&lbl_802D49F8, GRID);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  MapSetTerrainCost(&lbl_802D49F8, TERRAIN_BREAKABLE_DOOR, 1);
  MapSetBlockingArmies(&lbl_802D49F8, 0);
  if (UNIT->FLAGS2 & UNIT_AI_KNOWS_HOLES) {
    MapSetTerrainCost(MAP, TERRAIN_BRIDGE_COVER, 48);
  }
  if (LIMIT != -1) {
    MOVE = LIMIT;
  } else {
    MOVE = UnitGetMove(UNIT);
  }
  MapMeasureSteps(MAP, UNIT->UX, UNIT->UY, MOVE, FLIES_THROUGH, WALKS_THROUGH);
}
