#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/ai_functions.h"

// the hit chance of one side of the battle
s16 BattleSideHit(Battle8033AEACSide *SIDE) {
  return SIDE->hit;
}
