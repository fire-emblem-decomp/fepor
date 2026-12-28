#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/bases_draw.h"
#include "game/proto/bases_main.h"
#include "game/proto/module_release.h"

// lets go of the pictures and the layout, then of the process
void BasesDebugEnd(void *PROCESS) {
    BasesPicturesRelease();
    ModuleRelease((void *)((BasesDebugProc *)PROCESS)->W.MODULE);
    if (PROCESS != NULL) {
        BasesRectDestroy((sptr)PROCESS, 0);
    }
}
