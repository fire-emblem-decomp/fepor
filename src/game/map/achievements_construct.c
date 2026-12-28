#include "m2c/m2c_prelude.h"
#include "game/map/achievements_record.h"
#include "game/proto/map_functions.h"

void AchievementsConstruct(void *ACHIEVEMENTS, s32 BONUS) {
  ((Tbl80376504 *)ACHIEVEMENTS)->BASE = BONUS;
}
