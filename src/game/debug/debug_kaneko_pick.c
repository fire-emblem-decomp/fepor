#include "m2c/m2c_prelude.h"
#include "game/debug/menu_options.h"
#include "game/proto/menu.h"
#include "game/debug/debug_menu_objects.h"

struct Item80294428;
// the item "Kaneko" opens the debug menu
s32 DebugKanekoPick(struct Item80294428 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_80375A50, MENU);
  return 0;
}
