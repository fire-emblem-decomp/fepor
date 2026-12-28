#include "m2c/m2c_prelude.h"
#include "game/proto/skill_can_learn.h"
#include "game/proto/unit_stats.h"
#include "game/unit/skill_bits.h"
#pragma use_lmw_stmw on

PORT_LAYOUT(EducateSkill_layout_check,
  sizeof(Tbl80375488) == 0x28 && PORT_OFFSET(Tbl80375488, ID) == 0x18 &&
  PORT_OFFSET(Tbl80375488, ICON) == 0x19 && PORT_OFFSET(Tbl80375488, ALL_COUNT) == 0x1B &&
  PORT_OFFSET(Tbl80375488, ANY_COUNT) == 0x1C && PORT_OFFSET(Tbl80375488, ALL) == 0x20 &&
  PORT_OFFSET(Tbl80375488, ANY) == 0x24)

// the row of a skill that the set has, NULL without it
static inline void *find_skill(u32 *BITS, s32 SKILL) {
  s32 BIT = SKILL;
  while (BIT >= 32) {
    BITS++;
    BIT -= 32;
  }
  if (*BITS & (1 << BIT)) {
    return SkillGet(SKILL);
  }
  return NULL;
}

// whether a unit can learn a skill. it takes all the people, classes and items of one list and any of a second list
s32 SkillCanLearn(Tbl80375488 *SKILL, Unit802BB9C4 *UNIT) {
  s32 MATCHED;
  s32 i;
  s32 ALLOWED;
  s32 j;

  if (SKILL->ICON == 0) {
    return 0;
  }
  if (SKILL->ALL_COUNT == 0) {
    return 0;
  }
  MATCHED = 0;
  for (i = 0; i < SKILL->ALL_COUNT; i++) {
    if ((u8)UnitIsOrHas(UNIT, PORT_GADDR(void *, PORT_GET_BE32(&PORT_BPTR(u32, SKILL->ALL)[i])))) {
      MATCHED++;
    }
  }
  if (MATCHED != SKILL->ALL_COUNT) {
    return 0;
  }
  ALLOWED = 0;
  for (j = 0; j < SKILL->ANY_COUNT; j++) {
    if ((u8)UnitIsOrHas(UNIT, PORT_GADDR(void *, PORT_GET_BE32(&PORT_BPTR(u32, SKILL->ANY)[j])))) {
      ALLOWED = 1;
      break;
    }
  }
  if (SKILL->ANY_COUNT == 0) {
    ALLOWED = 1;
  }
  // smite takes the place of shove
  if (SKILL->ID == SID_TACKLE2 && find_skill(UNIT->SKILLW, SID_TACKLE) == NULL) {
    return 0;
  }
  return ALLOWED;
}
