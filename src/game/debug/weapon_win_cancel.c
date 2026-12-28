#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/weapon_window.h"

// "cancel" in the list of weapons of the battle preview: closes the window
s32 WeaponWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(WEAPON_WIN);
  return 0;
}
