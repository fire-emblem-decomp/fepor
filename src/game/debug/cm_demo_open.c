#include "m2c/m2c_prelude.h"
#include "game/debug/cm_demo_script.h"
#include "game/proto/debug_functions.h"
#include "game/proto/proc.h"

// opens the script demo of the debug menu (E_CmDemo)
void CmDemoOpen(void *PARENT) {
  ProcStartBlocking(lbl_80297700, PARENT);
}
