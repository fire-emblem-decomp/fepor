#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_grids.h"
#include "game/proto/map_route.h"
#include "game/unit/unit_record.h"

// the steps of a unit to every tile of the map, as if nobody stood in its way
void UnitMeasureMap(void *RECORD) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  MapSetBlockingArmies(&lbl_802D49F8, NULL);
  MapMeasureSteps(&lbl_802D49F8, UNIT->X, UNIT->Y, 1000, 0, 0);
}
