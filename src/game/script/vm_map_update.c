#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/map_route.h"
#include "game/map/map_grids.h"

// script call MapUpdate
void vm_MapUpdate(void) {
  MapUpdateUnits(&lbl_802D49F8);
}
