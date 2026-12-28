#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/ctrl_info_work.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"

void CtrlInfoKill(char *PROC) {
  SidebarProc *HINTS = (SidebarProc *)PROC;
  if (HINTS->W.RESOURCE != NULL) {
    TexturesReleaseSlot(&HINTS->W.RESOURCE);
  }
}
