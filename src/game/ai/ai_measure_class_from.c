#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on
void MapMeasureSteps(void *arg0, s8 arg1, s8 arg2, u16 arg3, s32 arg4, s32 arg5);
void MapSetBlockingArmies(Map802D49F8 *arg0, Unit802BB9C4Group *arg1);
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);

static inline s32 flies_through(Unit802BB9C4Class *JOB) {
  if (JOB != NULL) return UnitTstSkill(JOB->SKILL_BYTES, SID_FLYTHRU) != 0;
  return 1;
}

static inline s32 walks_through(Unit802BB9C4Class *JOB) {
  if (JOB != NULL) return UnitTstSkill(JOB->SKILL_BYTES, SID_WALKTHRU) != 0;
  return 0;
}

// the steps from any place for a class of an army. no class is a flier that passes over anything
void AiMeasureClassFrom(s32 X, s32 Y, Unit802BB9C4Class *JOB, Unit802BB9C4Group *ARMY, s32 GRID, s32 LIMIT) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  MapUseOwnGrid(MAP, GRID);
  MapSetClassCosts(&lbl_802D49F8, JOB);
  MapSetBlockingArmies(&lbl_802D49F8, ARMY);
  MapMeasureSteps(MAP, X, Y, LIMIT, flies_through(JOB), walks_through(JOB));
}
