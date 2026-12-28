#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call BMGetValue
s16 vm_BMGetValue(s32 INDEX) {
  return lbl_8033A708.VARS[INDEX];
}
