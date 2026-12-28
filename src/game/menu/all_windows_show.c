#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/menu/windows_hidden.h"

// the windows of all processes show again
void AllWindowsShow(void) {
    lbl_80375D88 -= 1;
}
