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

// "start" in the first window of the battle preview: the list of models, in place of the others
s32 PreviewWinStart(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinShow(CLASS_WIN);
  ToolWinHide(ANIME_WIN);
  ToolWinHide(ANIME_CONTROL);
  ToolWinHide(BATTLE_WIN);
  ToolWinHide(WEAPON_WIN);
  ToolWinHide(TEXTURE_WIN);
  ToolWinHide(SCENERY_WIN);
  PreviewFocusWindow((sptr)CLASS_WIN);
  return 0;
}
