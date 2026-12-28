#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions_apart.h"

#include "game/proto/map_buildings.h"

// draws the terrain of a battle, which is the current map
void TerrainDraw(void) {
  MapDraw((Obj8037554C *)MapGetCurrent());
}
