#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/map/mind_record.h"

// it is picked: the preparations go on with what MODE says
s32 SallyMembersPick(void) {
  lbl_802F99A8.MODE = 0x80;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
