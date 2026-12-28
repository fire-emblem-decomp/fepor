#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/anime_window.h"

// "cancel" in the list of animations: closes it and the window that plays them
s32 AnimeWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(ANIME_WIN);
  ToolWinHide(ANIME_CONTROL);
  return 0;
}
