#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/script/vm_record.h"
#include "game/map/achievement_index.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions_apart.h"
#include "game/proto/event_functions.h"
#include "game/proto/map_functions.h"

// whether the player has an achievement: its flag is set, or it has none, and its script says so. the script tells its text and its
// worth with AchieveSet
u8 AchievementTest(VmFunc *EVENT) {
  u8 HAS;
  s8 *FLAG;

  HAS = 0;
  FLAG = (s8 *)EventGetText(EVENT, EVENT->ARG[0]);
  if (*FLAG != 0 && !EventFlagGet(&lbl_8033A708.EVENT_FLAGS, (char *)FLAG)) {
    return 0;
  }
  VmEnter(NULL, EVENT);
  if (VmResume() != 0) {
    HAS = 1;
  }
  if (HAS) {
    AchievementIndex++;
  }
  return HAS;
}
