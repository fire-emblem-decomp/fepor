#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/map_functions.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapUseOwnGrid(void *MAP, s32 GRID);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
#ifdef __MWERKS__
void MapFillGrid(void *MAP, s32 GRID, s32 VALUE);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
void MapSetClassCosts(Map802D49F8 *MAP, Unit802BB9C4Class *CLASS);
s16 MapGetStepCost(void *MAP, s8 X, s8 Y);

#define ABS(v) ((v) < 0 ? -(v) : (v))

// marks the free tiles within a range that the unit's class can stand on
void MapMarkFreeTilesAround(void *RECORD, s32 RANGE) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  s8 UNIT_X;
  s8 UNIT_Y;
  s32 y;
  s32 x;

  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  for (y = lbl_802D49F8.MIN_Y; y <= lbl_802D49F8.MAX_Y - 1; y++) {
    for (x = lbl_802D49F8.MIN_X; x <= lbl_802D49F8.MAX_X - 1; x++) {
      if (ABS(UNIT_X - x) + ABS(UNIT_Y - y) <= RANGE) {
        if (lbl_802D49F8.units[((s8)y << 6) + (s8)x] == 0 && lbl_802D49F8.NO_STOP[((s8)y << 6) + (s8)x] == 0 &&
            lbl_802D49F8.SIGHT[((s8)y << 6) + (s8)x] != 0 && MapGetStepCost(&lbl_802D49F8, (s8)x, y) <= 30000) {
          lbl_802D49F8.TAIL.DIST[(s8)x + ((s8)y << 6)] = 0;
        }
      }
    }
  }
}
