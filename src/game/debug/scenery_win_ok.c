#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/scenery_window.h"

// "ok" shows the scenery that is picked and closes the window
s32 SceneryWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  ToolWinHide(SCENERY_WIN);
  PreviewSetTerrain(DropBoxGetSelected(SCENERY_WIN->TERRAIN_BOX), DropBoxGetSelected(SCENERY_WIN->SKY_BOX), DropBoxGetSelected(SCENERY_WIN->OBJ_BOX));
  return 0;
}
