#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/battle_preview.h"

// "exit" in the first window of the battle preview
s32 PreviewWinExit(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  PreviewExit();
  return 0;
}
