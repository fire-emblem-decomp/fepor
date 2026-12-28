#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call BMSetValue: one of the eight script variables in VARS
s16 vm_BMSetValue(s32 INDEX, s16 VALUE) {
  lbl_8033A708.VARS[INDEX] = VALUE;
  return VALUE;
}
