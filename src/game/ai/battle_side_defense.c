#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/ai_functions.h"

// what one side of the battle takes off a blow
s16 BattleSideDefense(Battle8033AEACSide *SIDE) {
  return SIDE->defense;
}
