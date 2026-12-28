#include "m2c/m2c_prelude.h"
#include "game/battle/battle_effect_count.h"
#include "game/proto/battle_functions.h"

// a battle scene begins: the effects in it are counted from 1 again
void BattleEffectsInit(void) {
    lbl_80375E58 = 0;
}
