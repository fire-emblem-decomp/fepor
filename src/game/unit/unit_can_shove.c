#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_weight.h"

// 1 when the unit can shove the target: it may weigh up to 2 more than the unit
s32 UnitCanShove(void *UNIT, void *TARGET) {
  s32 TARGET_WEIGHT = UnitGetWeight(TARGET);
  return TARGET_WEIGHT <= UnitGetWeight(UNIT) + 2;
}
