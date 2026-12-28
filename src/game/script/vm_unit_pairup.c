#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/map_route.h"
#include "game/unit/unit_lookup.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_stats.h"

// script call UnitPairup: the first unit carries the second
s32 vm_UnitPairup(u8 CARRIER_ID, u8 PASSENGER_ID) {
  Unit802BB9C4 *CARRIER;
  Unit802BB9C4 *PASSENGER;
  CARRIER = unit_by_id(CARRIER_ID);
  if (CARRIER == NULL || CARRIER->PERSON == NULL) {
    return 0;
  }
  PASSENGER = unit_by_id(PASSENGER_ID);
  if (PASSENGER == NULL || PASSENGER->PERSON == NULL) {
    return 0;
  }
  UnitSetPosition(PASSENGER, CARRIER->X + 1, CARRIER->Y);
  UnitPairup(CARRIER, PASSENGER);
  MapUpdateUnits(&lbl_802D49F8);
  return 1;
}
