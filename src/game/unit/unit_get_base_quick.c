// the cap is read as an s32 before the sum
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// base speed: person, class and gains, held under the class limit
s8 UnitGetBaseQuick(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_SPEED];
  s8 STAT = UNIT->PERSON->BASES[STAT_SPEED] + UNIT->CLASS->BASES[STAT_SPEED] + UNIT->GAINS[STAT_SPEED];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}
