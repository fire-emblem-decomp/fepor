#include "m2c/m2c_prelude.h"
#include "game/map/achievements_record.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions.h"

// the text of an achievement
char *AchievementsGetText(const void *OBJECT, s32 INDEX) {
  const Tbl80376504 *ACHIEVEMENTS = (const Tbl80376504 *)OBJECT;
  return MessageGet(ACHIEVEMENTS->names[INDEX]);
}
