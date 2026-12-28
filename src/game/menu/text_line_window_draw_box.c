#include "m2c/m2c_prelude.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

// the box of the window with one line of text
extern "C" void TextLineWindowDrawBox(V8029C1E0 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  LineBoxDraw(0, 0, 0x10);
}
