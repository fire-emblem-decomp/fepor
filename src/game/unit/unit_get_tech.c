// the cap is read as an s32 and the bonus comes from a second inline with an s8 result
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_tech.h"
#include "game/unit/unit_record.h"
#ifdef __MWERKS__
s8 UnitGetSkillBonus(Unit802BB9C4 *UNIT);
#endif
#include "game/proto/unit_stats.h"

static inline s8 base_stat(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_SKILL];
  s8 STAT = UNIT->PERSON->BASES[STAT_SKILL] + UNIT->CLASS->BASES[STAT_SKILL] + UNIT->GAINS[STAT_SKILL];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}

static inline s8 with_bonus(s8 STAT, Unit802BB9C4 *UNIT) {
  s8 RESULT = STAT + UnitGetSkillBonus(UNIT);
  if (RESULT < 0) RESULT = 0;
  return RESULT;
}

// effective skill: the base stat and the bonus of UnitGetSkillBonus
s8 UnitGetTech(Unit802BB9C4 *UNIT) {
  return with_bonus(base_stat(UNIT), UNIT);
}
