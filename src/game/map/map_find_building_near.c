#include "m2c/m2c_prelude.h"
#include "game/map/building_helpers.h"
#pragma use_lmw_stmw on

// the same as MapFindBuilding, on the tile or on one beside it
Ent8037554C *MapFindBuildingNear(Obj8037554C *MAP, s32 X, s32 Y, u32 WANTED, u32 UNWANTED) {
  Ent8037554C *BUILDING;
  s32 SIDE;
  s32 STEP;
  s32 STEP_X;
  s32 STEP_Y;

  BUILDING = building_at(MAP, X, Y, WANTED, UNWANTED);
  if (BUILDING != NULL) return BUILDING;
  for (SIDE = 0; SIDE < 4; SIDE++) {
    STEP = step_of_side(SIDE);
    STEP_X = step_x(STEP);
    STEP_Y = step_y(STEP);
    BUILDING = building_at(MAP, X + STEP_X, Y + STEP_Y, WANTED, UNWANTED);
    if (BUILDING != NULL) return BUILDING;
  }
  return NULL;
}
