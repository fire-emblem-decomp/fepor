#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_quick.h"

// 1 when the thief is faster than its victim
s32 UnitIsFasterThan(void *THIEF, void *VICTIM) {
  s32 VICTIM_SPEED = UnitGetQuick(VICTIM);
  return VICTIM_SPEED < UnitGetQuick(THIEF);
}
