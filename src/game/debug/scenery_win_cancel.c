#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/scenery_window.h"

// "cancel" in the window for the scenery of the battle preview: closes it
s32 SceneryWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide((void *)(sptr)SCENERY_WIN);
  return 0;
}
