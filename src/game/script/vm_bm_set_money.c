#include "m2c/m2c_prelude.h"
#include "game/proto/bm_state.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call BMSetMoney
s32 vm_BMSetMoney(s32 GOLD) {
  BMSetMoney(&lbl_8033A708, GOLD);
  return GOLD;
}
