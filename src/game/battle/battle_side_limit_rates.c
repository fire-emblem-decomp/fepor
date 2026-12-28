#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"

// holds the rates between 0 and 100
void BattleSideLimitRates(Battle8033AEACSide *SIDE) {
  if (SIDE->hit > 100) SIDE->hit = 100;
  if (SIDE->hit < 0) SIDE->hit = 0;
  if (SIDE->CRITICAL_RATE > 100) SIDE->CRITICAL_RATE = 100;
  if (SIDE->CRITICAL_RATE < 0) SIDE->CRITICAL_RATE = 0;
}
