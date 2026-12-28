#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions_apart.h"
#include "game/debug/texture_window.h"

void PreviewSetTexture(s32 INDEX);

// "ok" gives the fighter the texture the cursor of the list is on, and closes the window
s32 TextureWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(TEXTURE_WIN);
  PreviewSetTexture(ListBoxGetSelected(TEXTURE_WIN->LIST));
  return 0;
}
