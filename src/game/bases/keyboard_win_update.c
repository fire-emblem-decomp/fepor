#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"

// the keyboard reads the pad when it is on top. V7 of its class
extern "C" void KeyboardWinUpdate(Ctor801D00F4 *KEYBOARD) {
  KEYBOARD->V6();
}

#ifndef __MWERKS__
void Ctor801D00F4::V7(BasesListProc *) {
  KeyboardWinUpdate(this);
}
#endif
