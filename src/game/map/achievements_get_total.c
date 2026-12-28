#include "m2c/m2c_prelude.h"
#include "game/map/achievements_record.h"
#include "game/proto/map_functions.h"

static inline s32 experience_of(Tbl80376504 *ACHIEVEMENTS, s32 INDEX) { return ACHIEVEMENTS->vals[INDEX]; }

inline s32 sum_of(Tbl80376504 *ACHIEVEMENTS) {
  s32 SUM = 0;
  s32 i;
  for (i = 0; i < ACHIEVEMENTS->N; i++) {
    SUM += experience_of(ACHIEVEMENTS, i);
  }
  return SUM;
}

// the bonus experience the player has with what this chapter gives
s32 AchievementsGetTotal(Tbl80376504 *ACHIEVEMENTS) {
  return ACHIEVEMENTS->BASE + sum_of(ACHIEVEMENTS);
}
