#include "m2c/m2c_prelude.h"
#include "game/map/achievements_record.h"
#include "game/proto/map_functions.h"

// the bonus experience this chapter gives
s32 AchievementsGetSum(Tbl80376504 *ACHIEVEMENTS) {
  s32 SUM = 0;
  s32 i;
  for (i = 0; i < ACHIEVEMENTS->N; i++) {
    SUM += ACHIEVEMENTS->vals[i];
  }
  return SUM;
}
