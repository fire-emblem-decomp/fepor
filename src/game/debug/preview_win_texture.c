#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/texture_window.h"

// "texture" in the first window of the battle preview: the list of textures
s32 PreviewWinTexture(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinShow(TEXTURE_WIN);
  PreviewFocusWindow((sptr)TEXTURE_WIN);
  return 0;
}
