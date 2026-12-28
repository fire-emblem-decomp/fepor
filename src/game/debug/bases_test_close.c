#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/bases_draw.h"
#include "game/proto/bases_main.h"
#include "game/proto/module_release.h"

// the end of the roster test: gives up the textures and the messages of the base and its windows
void BasesTestClose(void *PROC) {
  BasesPicturesRelease();
  ModuleRelease((void *)((BasesTestProc *)PROC)->W.MODULE);
  if (PROC != NULL) {
    BasesRectDestroy((sptr)PROC, 0);
  }
}
