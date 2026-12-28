#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions_apart.h"

// the windows of a process show again
void WindowsShow(BasesListProc *PROCESS) {
    PROCESS->W.HIDDEN = (s8)((u8)PROCESS->W.HIDDEN - 1);
}
