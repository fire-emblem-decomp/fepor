#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lookup.h"

// script call UnitSetCpMTypeID
s32 vm_UnitSetCpMTypeID(u8 UNIT_ID, sptr KEY) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitSetCpMTypeID(UNIT, KEY);
  return 1;
}
