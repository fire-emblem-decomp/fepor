#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/ai_functions.h"

// how hard one side of the battle hits
s16 BattleSideAttack(Battle8033AEACSide *SIDE) {
  return SIDE->attack;
}
