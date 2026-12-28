#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call BMSetPhase
void vm_BMSetPhase(u8 PHASE) {
  lbl_8033A708.PHASE = PHASE;
}
