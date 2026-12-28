#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// the points of the support with a partner. the person's table says how many each level takes
u8 UnitGetSupportPoints(Unit802BB9C4 *UNIT, s32 PARTNER) {
  return UNIT->SUPPORT[PARTNER];
}
