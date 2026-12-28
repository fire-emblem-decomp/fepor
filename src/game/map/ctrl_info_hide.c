#include "m2c/m2c_prelude.h"
#include "game/map/ctrl_info_work.h"
#include "game/proto/proc.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/map/ctrl_info_script.h"

// takes the button hints away at once
void CtrlInfoHide(void) {
  SidebarProc *HINTS = PROC_VIEW_OF(SidebarProc, ProcFind(CTRL_INFO_SCRIPT));
  if (HINTS != NULL) {
    HINTS->W.DIRECTION = CTRL_INFO_OUT;
    HINTS->W.COUNT = 0;
    HINTS->W.ALPHA = 0;
  }
}
