#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/event_runner.h"

#include "game/debug/debug_page_strings.h"

// asks whether to show the lesson about the victory condition
s32 DebugTutorialDialogPick(void) {
  DialogTutorialOpen(EventGetParent(), (uptr)(lbl_8027F678 + 0x1D9), 0, 0);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
