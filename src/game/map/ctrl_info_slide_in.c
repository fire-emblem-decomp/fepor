#include "m2c/m2c_prelude.h"
#include "game/map/ctrl_info_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/map/ctrl_info_script.h"

// lets them slide in
void CtrlInfoSlideIn(void) {
  SidebarProc *HINTS = PROC_VIEW_OF(SidebarProc, ProcFind(CTRL_INFO_SCRIPT));
  if (HINTS != NULL) {
    HINTS->W.DIRECTION = CTRL_INFO_IN;
    HINTS->W.DELAY = 2;
  }
}
