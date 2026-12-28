#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"

// script call UnitSetEXP
s32 vm_UnitSetEXP(u8 UNIT_ID, s32 EXP) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL) {
    return 0;
  }
  UnitSetEXP(UNIT, EXP);
  return 0;
}
