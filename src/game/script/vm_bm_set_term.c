#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"
#include "game/proto/bm_state.h"

// script call BMSetTerm: sets one of the four goals of the chapter
s32 vm_BMSetTerm(s32 INDEX, sptr GOAL) {
  BMSetTerm(&lbl_8033A708, INDEX, (const char *)GOAL);
  return 1;
}
