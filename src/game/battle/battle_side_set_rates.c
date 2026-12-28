#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_functions.h"

// the rates against one opponent: hit less its avoid, critical less its critical avoid. a target next to its bonded partner
// takes no critical hits
void BattleSideSetRates(Battle8033AEACSide *SIDE, Battle8033AEACSide *TARGET) {
  if ((u8)BondBlocksCritical((Unit802BB9C4 *)TARGET->original) != 0) {
    SIDE->CRITICAL = 0;
  }
  SIDE->hit = SIDE->ACCURACY - TARGET->AVOID;
  SIDE->CRITICAL_RATE = SIDE->CRITICAL - TARGET->CRITICAL_AVOID;
}
