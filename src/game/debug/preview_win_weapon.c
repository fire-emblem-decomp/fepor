#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/weapon_window.h"

// "weapon" in the first window of the battle preview: the list of weapons
s32 PreviewWinWeapon(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinShow(WEAPON_WIN);
  PreviewFocusWindow((sptr)WEAPON_WIN);
  return 0;
}
