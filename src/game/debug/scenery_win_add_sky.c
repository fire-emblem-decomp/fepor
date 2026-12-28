#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/drop_box.h"
#include "game/debug/scenery_window.h"

// adds a name to the list of skies
void SceneryWinAddSky(void *SCREEN, void *NAME) {
  G80375CF8 *WINDOW = (G80375CF8 *)SCREEN;
  DropBoxAdd(WINDOW->SKY_BOX, (StrRaw *)NAME, 0);
}
