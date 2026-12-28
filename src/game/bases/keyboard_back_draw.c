#include "m2c/m2c_prelude.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"

// draws the frame around the keyboard and the buttons. V4 of its class
extern "C" void KeyboardBackDraw(V802A25C0 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  KeyboardFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
}

#ifndef __MWERKS__
void V802A25C0::V4(BasesListProc *OWNER) { KeyboardBackDraw(this, OWNER); }
#endif
