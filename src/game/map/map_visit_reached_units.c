#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#pragma cplusplus on
#include "game/proto/map_functions.h"
#pragma use_lmw_stmw on
#include "game/map/visitor.h"

extern "C" {

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return 0;
}

// visits every unit on a tile the last search reached in at least MIN_STEPS steps
void MapVisitReachedUnits(Visitor *VISITOR, s8 MIN_STEPS) {
  s8 Y;
  s8 X;
  for (Y = 0; Y < lbl_802D49F8.H; Y++) {
    for (X = 0; X < lbl_802D49F8.W; X++) {
      if (lbl_802D49F8.TAIL.DIST[Y * 0x40 + X] >= MIN_STEPS) {
        u8 ID = lbl_802D49F8.units[(Y << 6) + X];
        if (ID) {
          Unit802BB9C4 *UNIT = unit_by_id(ID);
          VISITOR->visit(UNIT);
        }
      }
    }
  }
}
}
