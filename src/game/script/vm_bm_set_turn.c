#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call BMSetTurn
void vm_BMSetTurn(s16 TURN) {
  lbl_8033A708.TURN = TURN;
}
