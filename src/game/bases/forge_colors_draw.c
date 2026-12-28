#include "m2c/m2c_prelude.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/forge_color_window.h"

// draws the bar of colours and the two buttons below it
extern "C" void ForgeColorsDraw(V802A16C4 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V3(OWNER);
  ColorBarDraw(22, 16, 0x10);
  DefaultButtonDraw(28, 64, 0x10);
  OkButtonDraw(136, 64, 0x10);
}

#ifndef __MWERKS__
void V802A16C4::V4(BasesListProc *OWNER) {
  ForgeColorsDraw(this, OWNER);
}
#endif
