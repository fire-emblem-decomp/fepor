#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/menu/window_client_position.h"

// where the help window points to, the chosen button. V9 of the class
PORT_MW_C Pos__10 EditorButtonsGetHelpPlace(const Win801D2650 *WINDOW) {
  return window_client_position(WINDOW, EDITOR_BUTTON_X, WINDOW->BUTTON * EDITOR_BUTTON_STEP + EDITOR_BUTTON_Y);
}

#ifndef __MWERKS__
Pos__10 Win801D2650::V9() const { return EditorButtonsGetHelpPlace(this); }
#endif
