#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/ai_functions.h"

// the side that attacks
Battle8033AEACSide *BattleAttacker(Battle8033AEAC *BATTLE) {
  return &BATTLE->sides[0];
}
