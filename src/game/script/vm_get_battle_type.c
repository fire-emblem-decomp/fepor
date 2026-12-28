#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/battle/battle_record.h"

// script call GetBattleType
s32 vm_GetBattleType(void) {
  return lbl_8033AEAC.flagsS;
}
