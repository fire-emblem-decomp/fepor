#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_weight.h"

// 1 when the unit can carry the target: at least 2 lighter, and no unit that moves again after acting
s32 UnitCanCarry(void *UNIT, void *TARGET) {
  s32 WEIGHT;
  if (UnitTstSkill(((Unit802BB9C4 *)TARGET)->SKILLS, SID_TWICE)) return 0;
  WEIGHT = UnitGetWeight(TARGET);
  return WEIGHT <= UnitGetWeight(UNIT) - 2;
}
