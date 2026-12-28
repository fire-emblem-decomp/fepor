#include "m2c/m2c_prelude.h"
#include "game/item/simple_class_change_work.h"
#include "game/proto/level_up.h"

// a step of the same script, shows the stats of the new class
void SimpleClassChangeShowStats(ItemClassChangeProc *PROC) {
  ClassChangePanelOpen((sptr)PROC->W.UNIT, PROC);
}
