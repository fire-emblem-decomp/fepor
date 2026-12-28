#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/menu/windows_hidden.h"

// hides the windows of all processes, until AllWindowsShow as many times
void AllWindowsHide(void) {
    lbl_80375D88 += 1;
}
