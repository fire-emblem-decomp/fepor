#include "m2c/m2c_prelude.h"
#include "game/map/map_light_script.h"
#include "game/map/map_light_work.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"

// brings the light of the map to PERCENT of what it was
void MapLightSet(s32 PERCENT, s32 TICKS, sptr PARENT) {
  MapLightProc *PROC;
  s32 DURATION;

  PROC = (MapLightProc *)ProcFind(MAP_LIGHT_SCRIPT);
  if (PROC == NULL) {
    PROC = (MapLightProc *)ProcStart(MAP_LIGHT_SCRIPT, (Proc802B0BB8 *)PARENT);
  } else {
    PROC->W.FROM = PROC->W.CURRENT;
    ProcGoto(PROC_OF(PROC), 0);
  }
  PROC->W.TO = PERCENT;
  DURATION = 1;
  if (TICKS != 0) {
    DURATION = TICKS;
  }
  PROC->W.DURATION = DURATION;
  PROC->W.ELAPSED = 0;
}
