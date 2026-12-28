#include "m2c/m2c_prelude.h"
#include "game/map/mind_record.h"
#include "game/menu/menu_work.h"
#include "game/map/mind_ids.h"

// the player has picked to wait in the command menu
s32 CmdWaitPick(void) {
  lbl_802F99A8.MODE = MIND_WAIT;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
