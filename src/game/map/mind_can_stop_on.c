#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

// whether the unit that moves may stop on a tile: in reach, not closed to it, and nobody else there. its own tile always counts
u8 MindCanStopOn(s8 X, s8 Y) {
  s16 STEPS = lbl_802D49F8.MOVE_STEPS[X + Y * 64];
  void *UNIT;

  if (STEPS < 0) {
    return 0;
  }
  if (STEPS == 0) {
    return 1;
  }
  if (lbl_802D49F8.NO_STOP[X + Y * 64] != 0) {
    return 0;
  }
  UNIT = unit_by_id(lbl_802D49F8.units[X + Y * 64]);
  if (UNIT != NULL && UNIT != lbl_802F99A8.UNIT) {
    return 0;
  }
  return 1;
}
