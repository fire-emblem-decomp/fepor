#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/bases_draw.h"

#include "game/proto/system_functions_apart.h"

// asks for the pictures and loads the layout
void BasesDebugLoad(void *PROCESS) {
    BasesPicturesPreload();
    ((BasesDebugProc *)PROCESS)->W.MODULE = (Hdr80375060 *)ModuleLoad((const char *)BasesRectsGetPath());
}
