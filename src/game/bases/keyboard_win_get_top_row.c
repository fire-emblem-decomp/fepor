#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"

// the first row of the keyboard that is shown. V11 of its class
extern "C" s16 KeyboardWinGetTopRow(const Ctor801D00F4 *KEYBOARD) {
  return KEYBOARD->TOP_ROW;
}
