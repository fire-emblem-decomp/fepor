#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/system_functions.h"
#pragma cplusplus on
#include "game/proto/ai_functions_apart.h"
extern "C" {
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#include "game/map/map_grids.h"
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
void MapSetBlockingArmies(Map802D49F8 *arg0, Unit802BB9C4Group *arg1);
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);

void MapMeasureSteps(Map802D49F8 *ARG0, u8 ARG1, u8 ARG2, u16 ARG3, u8 ARG4, u8 ARG5);

s16 MapGetStepCost(Map802D49F8 *ARG0, s8 ARG1, s8 ARG2);
extern char lbl_802732C8[];

#pragma push
#pragma opt_common_subs on

// finds the free tile nearest to a target tile that the unit can stand on and writes it over the target. the way is measured for
// a pegasus knight, so ground nobody can walk on is no detour
void UnitFindRescueTile(void *RECORD, s8 *X_INOUT, s8 *Y_INOUT) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  u8 *OUT_X = (u8 *)X_INOUT;
  u8 *OUT_Y = (u8 *)Y_INOUT;
  u8 SAVED;
  s32 ROW_INDEX;
  Map802D49F8 *ROW;
  Map802D49F8Tail *DIST_OWNER;
  u8 *GRID;
  Map802D49F8 *CELL;
  s32 BYTE_OFFSET;
  u16 COST;
  u16 BEST;
  s32 Y;
  s32 X;

  GRID = lbl_802D49F8.units;
  SAVED = GRID[UNIT->X + UNIT->Y * 64];
  GRID[UNIT->X + UNIT->Y * 64] = 0;
  MapUseOwnGrid(&lbl_802D49F8, 5);
  MapSetBlockingArmies(&lbl_802D49F8, 0);
  MapSetClassCosts(&lbl_802D49F8, JobGetByJID(lbl_802732C8 + 0x69));
  MapMeasureSteps(&lbl_802D49F8, *OUT_X, *OUT_Y, 0x40, 0, 0);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  DIST_OWNER = &lbl_802D49F8.TAIL;
  BEST = 9999;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    ROW_INDEX = (s32)(s8)Y * 64;
    for (X = lbl_802D49F8.MIN_X, ROW = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + ROW_INDEX); X <= lbl_802D49F8.MAX_X - 1; X++) {
      BYTE_OFFSET = ((s8)X + ROW_INDEX) * 2;
      if (*(s16 *)((u8 *)DIST_OWNER->DIST + BYTE_OFFSET) >= 0) {
        CELL = (Map802D49F8 *)((u8 *)ROW + (s8)X);
        if (CELL->NO_STOP[0] == 0 && !AiMustKeepOffTile(X, Y) && CELL->units[0] == 0 && MapGetStepCost(&lbl_802D49F8, X, Y) <= 30000) {
          if (BEST > (COST = *(s16 *)((u8 *)DIST_OWNER->DIST + BYTE_OFFSET))) {
            *OUT_X = X;
            BEST = COST;
            *OUT_Y = Y;
          }
        }
      }
    }
  }
  GRID[UNIT->X + UNIT->Y * 64] = SAVED;
}
#pragma pop

}
