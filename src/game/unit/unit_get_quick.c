// the cap is read as an s32 and the bonus comes from a second inline with an s8 result
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_quick.h"
#include "game/unit/unit_record.h"
#ifdef __MWERKS__
s32 UnitGetSpeedBonus(Unit802BB9C4 *UNIT);
#endif
#include "game/proto/unit_stats.h"

static inline s32 base_stat(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_SPEED];
  s8 STAT = UNIT->PERSON->BASES[STAT_SPEED] + UNIT->CLASS->BASES[STAT_SPEED] + UNIT->GAINS[STAT_SPEED];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}

static inline s8 with_bonus(s32 STAT, Unit802BB9C4 *UNIT) {
  s8 RESULT = STAT + UnitGetSpeedBonus(UNIT);
  if (RESULT < 0) RESULT = 0;
  return RESULT;
}

// effective speed: the base stat and the bonus of UnitGetSpeedBonus
s8 UnitGetQuick(Unit802BB9C4 *UNIT) {
  return with_bonus(base_stat(UNIT), UNIT);
}
