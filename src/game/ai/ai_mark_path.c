#include "m2c/m2c_prelude.h"
#include "game/proto/ai_mark_path.h"
#include "game/map/map_grids.h"
#include "game/proto/map_route.h"

#pragma use_lmw_stmw on

static inline u8 outside_map(s32 X, s32 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

static inline void set_cell(Map802D49F8 *MAP, s8 X, s8 Y, u16 VALUE) {
  ((u16 *)MAP->TAIL.DIST)[X + (Y << 6)] = VALUE;
}

// writes a value into a tile and those along a path. the path is a string with the digits of a number pad, 4 is left, 6
// right, 8 up and 2 down
void AiMarkPath(s32 X, s32 Y, u8 *PATTERN, s32 GRID, u16 VALUE) {
  Map802D49F8 *MAP = &lbl_802D49F8;

  MapUseOwnGrid(MAP, GRID);
  set_cell(&lbl_802D49F8, X, Y, VALUE);
  while (*PATTERN != 0) {
    switch (*PATTERN) {
    case '4':
      X--;
      break;
    case '6':
      X++;
      break;
    case '8':
      Y--;
      break;
    case '2':
      Y++;
      break;
    }
    if (!outside_map(X, Y)) {
      set_cell(MAP, X, Y, VALUE);
    }
    PATTERN++;
  }
}
