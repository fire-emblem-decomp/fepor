#include "m2c/m2c_prelude.h"
#include "game/map/map_light_script.h"
#include "game/map/map_light_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_map_model.h"

// a unit that stays as bright as it is while the map gets darker, one of the two in a fight
void MapLightKeepUnit(void *UNIT) {
  MapLightProc *PROC = PROC_VIEW_OF(MapLightProc, ProcFind(MAP_LIGHT_SCRIPT));
  if (PROC != NULL && UNIT != NULL) {
    PROC->W.ITEMS[PROC->W.COUNT] = UNIT;
    PROC->W.COUNT++;
    UnitSetLight((sptr)UNIT, 1, 1);
  }
}
