#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/class_window.h"

// "cancel" in the list of models of the battle preview: closes the window
s32 ClassWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(CLASS_WIN);
  return 0;
}
