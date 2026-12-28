#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

extern "C" {

// draws the window with the selected item and the convoy: its frame, then its lines
void ConvoyWindowDraw(V802A0278 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V13(OWNER);
  WINDOW->V14(OWNER);
}

}
