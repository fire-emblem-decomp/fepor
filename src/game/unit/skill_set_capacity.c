#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/skill_bits.h"

// how much of a unit's capacity the skills of a set take
s32 SkillSetCapacity(u32 *BITS) {
  s32 COST = 0;
  u8 i;

  for (i = 0; i < SKILL_COUNT; i++) {
    if (skill_in(BITS, i)) {
      COST += skill_in(BITS, i)->COST;
    }
  }
  return COST;
}
