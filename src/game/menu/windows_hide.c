#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions_apart.h"

// hides the windows of a process, until WindowsShow as many times
void WindowsHide(BasesListProc *PROCESS) {
    PROCESS->W.HIDDEN = (s8)((u8)PROCESS->W.HIDDEN + 1);
}
