// the cap is read as an s32 before the sum
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// base skill: person, class and gains, held under the class limit
s8 UnitGetBaseTech(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_SKILL];
  s8 STAT = UNIT->PERSON->BASES[STAT_SKILL] + UNIT->CLASS->BASES[STAT_SKILL] + UNIT->GAINS[STAT_SKILL];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}
