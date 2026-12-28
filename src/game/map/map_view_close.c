#include "m2c/m2c_prelude.h"
#include "game/map/map_view_script.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"

// ends the process that draws the map (E_BMapVisualize)
void MapViewClose(void) {
  ProcEndScript(MAP_VIEW_SCRIPT);
}
