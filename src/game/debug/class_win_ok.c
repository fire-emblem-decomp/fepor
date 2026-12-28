#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/widget_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/class_window.h"
#include "game/debug/anime_window.h"

// "ok" in the list of models: shows the model, and the list of its animations in place of this one
s32 ClassWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  u8 LIT;
  ToolWinShow(ANIME_WIN);
  ToolWinHide(CLASS_WIN);
  LIT = DropBoxGetSelected(CLASS_WIN->LIGHT_BOX) != 0;
  PreviewPickModel(ListBoxGetSelected(CLASS_WIN->LIST), LIT);
  PreviewFocusWindow((sptr)ANIME_WIN);
  return 0;
}
