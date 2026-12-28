// the cap is read as an s32 before the sum
#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

// base defense: person, class and gains, held under the class limit
s8 UnitGetBaseDef(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_DEFENSE];
  s8 STAT = UNIT->PERSON->BASES[STAT_DEFENSE] + UNIT->CLASS->BASES[STAT_DEFENSE] + UNIT->GAINS[STAT_DEFENSE];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}
