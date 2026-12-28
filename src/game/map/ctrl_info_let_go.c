#include "m2c/m2c_prelude.h"
#include "game/map/ctrl_info_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/map/ctrl_info_script.h"

// the line of text goes away again when nobody needs it
void CtrlInfoLetGo(void) {
  SidebarProc *HINTS = PROC_VIEW_OF(SidebarProc, ProcFind(CTRL_INFO_SCRIPT));
  if (HINTS != NULL) {
    HINTS->W.FLAGS &= ~CTRL_INFO_STAYS;
  }
}
