#include "m2c/m2c_prelude.h"
#include "game/map/ctrl_info_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/map/ctrl_info_script.h"

// lets them slide out. the callers pass different things and it looks at none of them
void CtrlInfoSlideOut(void *ARG0) {
  SidebarProc *HINTS = PROC_VIEW_OF(SidebarProc, ProcFind(CTRL_INFO_SCRIPT));
  if (HINTS != NULL) {
    HINTS->W.DIRECTION = CTRL_INFO_OUT;
    HINTS->W.DELAY = 0;
  }
}
