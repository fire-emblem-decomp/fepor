#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#include "game/proto/map_route.h"

static inline void measure_from(Unit802BB9C4 *UNIT) {
  Unit802BB9C4 *PASSENGER = UNIT->LINK;
  lbl_802D49F8.units[UNIT->X + (UNIT->Y << 6)] = 0;
  MapUseOwnGrid(&lbl_802D49F8, 5);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  MapSetBlockingArmies(&lbl_802D49F8, NULL);
  MapMeasureSteps(&lbl_802D49F8, UNIT->X, UNIT->Y, 1000, 0, 0);
  MapSetClassCosts(&lbl_802D49F8, PASSENGER->CLASS);
  MapSetBlockingArmies(&lbl_802D49F8, PASSENGER->GROUP);
}

#pragma use_lmw_stmw on
// finds the free tile nearest to a carrier where its passenger can stand, for the moment the carrier dies. -1 when there is
// none
void UnitFindTileForPassenger(Unit802BB9C4 *CARRIER, s8 *OUT_X, s8 *OUT_Y) {
  u16 BEST;
  u16 COST;
  s32 y;
  s32 x;

  measure_from(CARRIER);
  *OUT_X = -1;
  BEST = 0x7FFF;
  *OUT_Y = -1;
  for (y = lbl_802D49F8.MIN_Y; y <= lbl_802D49F8.MAX_Y - 1; y++) {
    for (x = lbl_802D49F8.MIN_X; x <= lbl_802D49F8.MAX_X - 1; x++) {
      if (MapGetStepCost(&lbl_802D49F8, x, y) > 30000) {
        continue;
      }
      if (lbl_802D49F8.units[((s8)y << 6) + (s8)x] != 0) {
        continue;
      }
      if (lbl_802D49F8.terrain[((s8)y << 6) + (s8)x] == 0x37) {
        continue;
      }
      if (BEST > (COST = lbl_802D49F8.TAIL.DIST[(s8)x + ((s8)y << 6)])) {
        *OUT_X = x;
        BEST = COST;
        *OUT_Y = y;
      }
    }
  }
  lbl_802D49F8.units[CARRIER->X + (CARRIER->Y << 6)] = CARRIER->ID;
}
