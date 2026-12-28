#include "m2c/m2c_prelude.h"
#include "game/map/ctrl_info_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/ctrl_info_script.h"

// the same a moment later, so that they stay for a cursor that only passes
void CtrlInfoSlideOutLater(void *ARG0) {
  SidebarProc *HINTS = PROC_VIEW_OF(SidebarProc, ProcFind(CTRL_INFO_SCRIPT));
  if (HINTS != NULL) {
    HINTS->W.DIRECTION = CTRL_INFO_OUT;
    HINTS->W.DELAY = 14;
  }
}
