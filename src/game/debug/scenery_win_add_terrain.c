#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/drop_box.h"
#include "game/debug/scenery_window.h"

// adds a name to the list of terrains
void SceneryWinAddTerrain(void *SCREEN, void *NAME) {
  G80375CF8 *WINDOW = (G80375CF8 *)SCREEN;
  DropBoxAdd(WINDOW->TERRAIN_BOX, (StrRaw *)NAME, 0);
}
