#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_functions.h"

// the capacity a unit has taken: that of its skills without those of its class
s32 UnitGetTakenCapacity(Unit802BB9C4 *UNIT) {
  s32 TAKEN = SkillSetCapacity(UNIT->SKILLW);
  return TAKEN - SkillSetCapacity(UNIT->CLASS->SKILLW);
}
