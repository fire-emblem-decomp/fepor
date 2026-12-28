#include "m2c/m2c_prelude.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/system_functions.h"

// the row of a skill that the set has, NULL without it
void *SkillSetFind(u32 *BITS, u8 SKILL) {
  s32 BIT = SKILL;

  if (BIT < 0) {
    return NULL;
  }
  while (BIT >= 32) {
    BITS++;
    BIT -= 32;
  }
  if (*BITS & (1 << BIT)) {
    return SkillGet(SKILL);
  }
  return NULL;
}
