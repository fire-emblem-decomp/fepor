#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#pragma cplusplus on
#include "game/proto/map_functions.h"
#include "game/map/visitor.h"
#pragma use_lmw_stmw on

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return 0;
}

// visits the units on the four tiles around one, as far as no wall is between
extern "C" void MapVisitUnitsAround(Visitor *VISITOR, s32 TILE_X, s32 TILE_Y) {
  s8 Y = TILE_Y;
  s8 X = TILE_X;
  Unit802BB9C4 *UNIT;

  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_UP) {
    UNIT = unit_by_id(lbl_802D49F8.units[X + ((s8)(Y - 1) << 6)]);
    if (UNIT) {
      VISITOR->visit(UNIT);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_RIGHT) {
    UNIT = unit_by_id(lbl_802D49F8.units[(s8)(X + 1) + (Y << 6)]);
    if (UNIT) {
      VISITOR->visit(UNIT);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_DOWN) {
    UNIT = unit_by_id(lbl_802D49F8.units[X + ((s8)(Y + 1) << 6)]);
    if (UNIT) {
      VISITOR->visit(UNIT);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_LEFT) {
    UNIT = unit_by_id(lbl_802D49F8.units[(s8)(X - 1) + (Y << 6)]);
    if (UNIT) {
      VISITOR->visit(UNIT);
    }
  }
}
