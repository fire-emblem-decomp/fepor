#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"

// how many columns the keyboard has. V13 of its class
extern "C" s16 KeyboardWinGetColumns(const Ctor801D00F4 *KEYBOARD) {
  return KEYBOARD->COLUMNS;
}
