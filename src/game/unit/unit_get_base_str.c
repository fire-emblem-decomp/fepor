// the cap is read as an s32 before the sum
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"
// base strength: person, class and gains, held under the class limit
s8 UnitGetBaseStr(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_STRENGTH];
  s8 STAT = UNIT->PERSON->BASES[STAT_STRENGTH] + UNIT->CLASS->BASES[STAT_STRENGTH] + UNIT->GAINS[STAT_STRENGTH];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}
