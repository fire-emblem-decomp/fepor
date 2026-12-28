#include "m2c/m2c_prelude.h"
#include "game/map/achievement_index.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"
#include "game/map/achievements_record.h"

#ifdef PORT_GAME_SDK
char *strcpy(char *TO, const char *FROM);
#endif

// script call AchieveSet: the text of an achievement and the bonus experience for it, half of it in the hardest mode and half as
// much again in the easiest
s32 vm_AchieveSet(char *SRC, s32 VAL) {
  u8 MODE;

  strcpy(CurrentAchievements->names[AchievementIndex], SRC);
  MODE = lbl_8033A708.DIFFICULTY;
  if (MODE == DIFFICULTY_MANIAC) {
    VAL /= 2;
  }
  if (MODE == DIFFICULTY_EASY) {
    VAL += VAL / 2;
  }
  CurrentAchievements->vals[AchievementIndex] = VAL;
  return 1;
}
