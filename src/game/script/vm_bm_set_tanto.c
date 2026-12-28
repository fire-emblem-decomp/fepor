#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"

#include "game/map/game_state.h"

void BMSetTanto(void *STATE, u8 PLAYER, u8 ENEMY, u8 THIRD, u8 BROTHER);

// script call BMSetTanto: who plays each army
s32 vm_BMSetTanto(s32 PLAYER, s32 ENEMY, s32 THIRD, s32 BROTHER) {
  BMSetTanto(&lbl_8033A708, PLAYER, ENEMY, THIRD, BROTHER);
  return 1;
}
