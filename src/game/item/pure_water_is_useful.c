#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/map/mind_record.h"

// pure water can be used again once the last one has begun to wear off
s32 PureWaterIsUseful(void) {
  return UnitStatesAllowPureWater(&lbl_802F99A8.UNIT->ST);
}
