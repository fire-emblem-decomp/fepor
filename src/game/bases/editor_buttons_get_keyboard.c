#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/proto/bases_functions_apart.h"

// the number of the keyboard the chosen button goes to, -1 for the other buttons
extern "C" s16 EditorButtonsGetKeyboard(const Win801D2650 *WINDOW) {
  s16 KEYBOARD = -1;
  if (WINDOW->BUTTON == EDITOR_SELECT) {
    KEYBOARD = 0;
  }
  return KEYBOARD;
}
