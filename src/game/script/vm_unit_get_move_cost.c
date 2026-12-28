#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lookup.h"
#include "game/map/map_grids.h"
#include "game/proto/map_route.h"

// script call UnitGetMoveCost: what a kind of terrain costs the unit, -1 for one it can't enter
s16 vm_UnitGetMoveCost(u8 UNIT_ID, s32 TERRAIN) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  s16 COST;
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  COST = lbl_802D49F8.TAIL.TERRAIN_COST_U[TERRAIN];
  {
    s16 RESULT = COST;
    if (COST > 30000) {
      RESULT = -1;
    }
    return RESULT;
  }
}
