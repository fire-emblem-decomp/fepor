#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/map/ctrl_info_script.h"

void CtrlInfoOpen(sptr PARENT) {
  if (ProcFind(CTRL_INFO_SCRIPT) == NULL) {
    ProcStart(CTRL_INFO_SCRIPT, (Proc802B0BB8 *)PARENT);
  }
}
