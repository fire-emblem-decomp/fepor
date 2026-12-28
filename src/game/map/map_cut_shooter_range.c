#include "m2c/m2c_prelude.h"
#include "game/proto/map_cut_shooter_range.h"
#include "game/map/map_grids.h"
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);

#pragma use_lmw_stmw on
// takes the tiles behind a shooter out of its range
void MapCutShooterRange(Map802D49F8 *MAP, s8 SHOOTER_X, s8 SHOOTER_Y, u8 FACING) {
  s32 Y;
  s32 X;

  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.TAIL.DIST[(s8)X + ((s8)Y << 6)] < 0) {
        continue;
      }
      if (lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] != 0) {
        continue;
      }
      if (AiMustKeepOffTile(X, Y)) {
        continue;
      }
      switch (FACING) {
      case STEP_LEFT:
        if (SHOOTER_X < X) {
          MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)] = -1;
          MAP->REACH[(s8)X + ((s8)Y << 6)] = 0;
        }
        break;
      case STEP_RIGHT:
        if (X < SHOOTER_X) {
          MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)] = -1;
          MAP->REACH[(s8)X + ((s8)Y << 6)] = 0;
        }
        break;
      case STEP_UP:
        if (SHOOTER_Y < Y) {
          MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)] = -1;
          MAP->REACH[(s8)X + ((s8)Y << 6)] = 0;
        }
        break;
      case STEP_DOWN:
        if (Y < SHOOTER_Y) {
          MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)] = -1;
          MAP->REACH[(s8)X + ((s8)Y << 6)] = 0;
        }
        break;
      }
    }
  }
}
