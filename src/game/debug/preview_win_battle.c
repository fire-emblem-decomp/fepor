#include "m2c/m2c_prelude.h"
#include "game/proto/battle_preview.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/battle_window.h"
#include "game/debug/scenery_window.h"
#include "game/debug/weapon_window.h"
#include "game/debug/class_window.h"
#include "game/debug/texture_window.h"
#include "game/debug/anime_window.h"
#include "game/proto/debug_functions.h"

// "battle" in the first window of the battle preview: the window for a whole fight, in place of the others
s32 PreviewWinBattle(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(CLASS_WIN);
  ToolWinHide(ANIME_WIN);
  ToolWinHide(ANIME_CONTROL);
  ToolWinHide(WEAPON_WIN);
  ToolWinHide(TEXTURE_WIN);
  ToolWinHide(SCENERY_WIN);
  ToolWinShow(BATTLE_WIN);
  PreviewFocusWindow((sptr)BATTLE_WIN);
  return 0;
}
