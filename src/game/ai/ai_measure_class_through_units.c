#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on
#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
void MapSetBlockingArmies(Map802D49F8 *arg0, Unit802BB9C4Group *arg1);
void MapMeasureSteps(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

static inline s32 flies_through(Unit802BB9C4Class *JOB) {
  if (JOB != NULL) {
    return UnitTstSkill(JOB->SKILL_BYTES, SID_FLYTHRU) != 0;
  }
  return 1;
}

static inline s32 walks_through(Unit802BB9C4Class *JOB) {
  if (JOB != NULL) {
    return UnitTstSkill(JOB->SKILL_BYTES, SID_WALKTHRU) != 0;
  }
  return 0;
}

// the steps from any place for a class, through anybody. no class is a flier that passes over anything
void AiMeasureClassThroughUnits(s8 X, s8 Y, Unit802BB9C4Class *JOB, s32 GRID, u16 LIMIT) {
  void *MAP = &lbl_802D49F8;

  MapUseOwnGrid(MAP, GRID);
  MapSetClassCosts(&lbl_802D49F8, JOB);
  MapSetBlockingArmies(&lbl_802D49F8, 0);
  MapMeasureSteps(MAP, X, Y, LIMIT, flies_through(JOB), walks_through(JOB));
}
