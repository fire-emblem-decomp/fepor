#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions_apart.h"
#include "game/debug/weapon_window.h"

void PreviewPickWeapon(s32 INDEX);

// "ok" gives the fighter the weapon the cursor of the list is on, and closes the window
s32 WeaponWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(WEAPON_WIN);
  PreviewPickWeapon(ListBoxGetSelected(WEAPON_WIN->LIST));
  return 0;
}
