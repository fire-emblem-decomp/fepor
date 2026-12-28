#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/map/ctrl_info_script.h"

void CtrlInfoClose(void) {
    ProcEndScript(CTRL_INFO_SCRIPT);
}
