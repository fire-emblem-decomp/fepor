#include "m2c/m2c_prelude.h"
#include "game/menu/help_window_record.h"
#include "game/proto/help_window.h"
#include "game/menu/menu_work.h"

// b in the menu of the full bag closes the help window at most, something has to go
s32 FullBagMenuCancel(void) {
  return (u8)HelpIsOpen(&lbl_8033AD68) ? MENU_HELP_CLOSE : MENU_SOUND_MISS;
}
