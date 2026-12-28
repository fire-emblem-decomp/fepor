#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"

// the constructor of a process with windows
BasesListProc *WindowListInit(BasesListProc *PROCESS) {
    PROCESS->W.HIDDEN = 0;
    WindowListMakeEmpty(&PROCESS->W.LIST);
    return PROCESS;
}
