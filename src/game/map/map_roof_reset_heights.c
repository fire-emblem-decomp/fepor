#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_record_names.h"

#include "game/map/map_look.h"

// works the heights of the map out again from the buildings as they are
void MapRoofResetHeights(void) {
  if (lbl_8037554C != 0) {
    MapUpdateHeights(lbl_8037554C, 0);
  }
}
