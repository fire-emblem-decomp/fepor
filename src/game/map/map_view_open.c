#include "m2c/m2c_prelude.h"
#include "game/map/map_view_script.h"
#include "game/system/proc_commands.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"

void MapViewOpen(void) {
  ProcStart(MAP_VIEW_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_LOW);
}
