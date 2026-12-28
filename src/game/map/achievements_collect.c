#include "m2c/m2c_prelude.h"
#include "game/event/event_ids.h"
#include "game/map/achievement_index.h"
#include "game/map/achievements_record.h"
#include "game/proto/map_functions.h"
#include "game/proto/event_runner.h"

// goes through the achievements of the chapter's scripts and notes those the player has
void AchievementsCollect(void *OBJECT) {
  Tbl80376504 *ACHIEVEMENTS = OBJECT;

  AchievementIndex = 0;
  CurrentAchievements = ACHIEVEMENTS;
  ACHIEVEMENTS->f224 = EventCountPassing(EVENT_ACHIEVE, (u8 (*)(void *))AchievementTest);
  ACHIEVEMENTS->f220 = EventCount(EVENT_ACHIEVE);
}
