#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

extern "C" {
// draws the window with one line of text: the box, then the line
void TextLineWindowDraw(V8029C1E0 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V9(OWNER);
  WINDOW->V10(OWNER);
}
}
