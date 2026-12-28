#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/bases_draw.h"

#include "game/proto/system_functions_apart.h"

// loads the textures and the messages of the base for the roster test
void BasesTestLoad(void *PROC) {
  BasesPicturesPreload();
  ((BasesTestProc *)PROC)->W.MODULE = (Hdr80375060 *)ModuleLoad((const char *)BasesRectsGetPath());
}
