#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"

// the unit under the cursor
Unit802BB9C4 *UnitAtCursor(void) {
  u8 ID = lbl_802D49F8.units[(s8)lbl_8033A708.GRID_X + ((s8)lbl_8033A708.GRID_Y * 64)];
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}
