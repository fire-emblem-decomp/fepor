#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions.h"

// the last step of E_STONE: whoever fired gets what it won
void StoneFinish(void) {
  lbl_8033AEAC.flagsS = (s32)(lbl_8033AEAC.flagsS | BATTLE_ONE_SIDE);
  BattleWriteBack(&lbl_8033AEAC);
}
