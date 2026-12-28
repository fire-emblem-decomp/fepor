#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

// sets which army a unit belongs to, 0 leaves it
void UnitSetAffiliation(Unit802BB9C4 *UNIT, u8 AFFILIATION) {
  if (AFFILIATION != 0) {
    UNIT->AFFILIATION = AFFILIATION;
  }
}
