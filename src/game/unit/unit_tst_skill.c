#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/skill_bits.h"

// whether the set has a skill
u8 UnitTstSkill(void *BITS, u8 SKILL) {
  return skill_in(BITS, SKILL) != NULL;
}
