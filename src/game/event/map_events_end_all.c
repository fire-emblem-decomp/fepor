#include "m2c/m2c_prelude.h"
#include "game/script/event_units_script.h"
#include "game/proto/map_functions.h"
#include "game/script/event_vm_threads.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/proto/mu_effect.h"
#include "game/proto/event_runner.h"
#include "game/proto/lesson.h"

// ends the running event and everything that is shown on the map, before a lesson leaves it. PROC is not used
void MapEventsEndAll(void *PROC) {
  EventStop(0);
#ifndef __MWERKS__
  // an event of the lesson's map was cut off here. the original leaves it on the script thread of the lessons, so the next one goes back
  // into it when it is over and gives its item again. after a few times the bag is full, and nobody can answer where the item goes
  VmClearThread(&lbl_8032A080);
#endif
  BuildEndAll();
  ProcEndScript(EventUnitsScript);
  MapEffectsEndAll();
  MapWindowsClose();
  MuEffectsEnd();
}
