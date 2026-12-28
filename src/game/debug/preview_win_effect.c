#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/effect_window.h"

// "effect" in the first window of the battle preview: the list of effects
s32 PreviewWinEffect(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinShow(lbl_80375E50);
  PreviewFocusWindow((sptr)lbl_80375E50);
  return 0;
}
