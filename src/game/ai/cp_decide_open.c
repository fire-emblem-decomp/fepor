#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/proc.h"
#include "game/ai/cp_decide_script.h"

// starts the turns of the units one after the other
void CpDecideOpen(sptr PARENT) {
  ProcStartBlocking(lbl_80298708, (void *)PARENT);
}
