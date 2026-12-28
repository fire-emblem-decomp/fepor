#include "m2c/m2c_prelude.h"
#include "game/unit/disp_load_whole_script.h"
#include "game/proto/proc.h"

// loads the models of all units before SCENE_OPENING goes on
void UnitsOpenModelLoad(sptr PARENT) {
  ProcStartBlocking(lbl_8028E040, (void *)PARENT);
}
