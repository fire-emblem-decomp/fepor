#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/scenery_window.h"

// "bg" in the first window of the battle preview: the list of terrains and skies
s32 PreviewWinBg(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinShow(SCENERY_WIN);
  PreviewFocusWindow((sptr)SCENERY_WIN);
  return 0;
}
