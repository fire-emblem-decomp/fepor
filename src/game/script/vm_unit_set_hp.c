#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/unit_stats.h"

// script call UnitSetHP
s32 vm_UnitSetHP(u8 UNIT_ID, s32 HP) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL) {
    return 0;
  }
  UnitSetHP(UNIT, HP);
  return 0;
}
