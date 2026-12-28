#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"

// how many rows the keyboard has. V14 of its class
extern "C" s16 KeyboardWinGetRows(const Ctor801D00F4 *KEYBOARD) {
  return KEYBOARD->ROWS;
}
