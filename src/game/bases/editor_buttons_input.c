#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"

// V7 of the four buttons, their input
extern "C" void EditorButtonsInput(Win801D2650 *WINDOW) {
  WINDOW->V6();
}

#ifndef __MWERKS__
void Win801D2650::V7(BasesListProc *) { EditorButtonsInput(this); }
#endif
