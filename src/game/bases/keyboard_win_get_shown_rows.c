#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"

// how many rows of the keyboard are shown. V12 of its class
extern "C" s16 KeyboardWinGetShownRows(const Ctor801D00F4 *KEYBOARD) {
  return KEYBOARD->SHOWN_ROWS;
}
