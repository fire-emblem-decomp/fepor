#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_grids.h"

// works out again which sides of the tiles are open. without CLOSE_EDGE units can walk off the map (SetOutLink)
void MapUpdateSides(void *MAP, u8 CLOSE_EDGE) {
  MapInitSides(&lbl_802D49F8);
  MapReadLinks(MAP);
  if (CLOSE_EDGE) {
    MapCloseBorder(&lbl_802D49F8);
  }
}
