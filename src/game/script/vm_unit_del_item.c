#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lookup.h"

// script call UnitDelItem
s32 vm_UnitDelItem(u8 UNIT_ID, s32 SLOT_INDEX) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitDelItem(UNIT, SLOT_INDEX);
  return 1;
}
