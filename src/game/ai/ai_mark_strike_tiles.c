#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/map/map_grids.h"
#include "game/proto/map_route.h"
#pragma use_lmw_stmw on

// marks the tiles from which a weapon or staff hits a place, in the reach grid and as the only ones in GRID that are not
// below 0
void AiMarkStrikeTiles(s32 X, s32 Y, s32 MIN_RANGE, s32 MAX_RANGE, s32 GRID) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 NEAR_Y;
  s32 NEAR_X;

  MapFillGrid(MAP, MAP_GRID_REACH, 0);
  MapUseOwnGrid(&lbl_802D49F8, GRID);
  MapMarkWeaponRange(&lbl_802D49F8, X, Y, MIN_RANGE, MAX_RANGE);
  X0 = X - MAX_RANGE;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = Y - MAX_RANGE;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = X + MAX_RANGE;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = Y + MAX_RANGE;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (NEAR_Y = Y0; NEAR_Y <= Y1; NEAR_Y++) {
    for (NEAR_X = X0; NEAR_X <= X1; NEAR_X++) {
      if (MAP->TAIL.DIST[(s8)NEAR_X + ((s8)NEAR_Y << 6)] >= 0 && MAP->REACH[(s8)NEAR_X + ((s8)NEAR_Y << 6)] == 0) {
        MAP->TAIL.DIST[(s8)NEAR_X + ((s8)NEAR_Y << 6)] = -1;
      }
    }
  }
}
