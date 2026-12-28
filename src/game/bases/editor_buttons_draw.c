#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/proto/bases_draw.h"

// draws the frame and the four buttons, V4 of the class
extern "C" void EditorButtonsDraw(Win801D2650 *WINDOW, BasesListProc *OWNER) {
  s16 Y;
  s32 i;
  WINDOW->V10(OWNER);
  WINDOW->V3(OWNER);
  Y = EDITOR_BUTTON_Y;
  for (i = 0; i < EDITOR_BUTTONS; i++) {
    KeyboardWordDraw(EDITOR_BUTTON_X, Y, i, i == WINDOW->BUTTON, WINDOW->DRAW_FLAGS);
    Y += EDITOR_BUTTON_STEP;
  }
}

#ifndef __MWERKS__
void Win801D2650::V4(BasesListProc *OWNER) { EditorButtonsDraw(this, OWNER); }
#endif
