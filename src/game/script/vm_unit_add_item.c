#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_add_item.h"
#include "game/unit/unit_lookup.h"

// script call UnitAddItem
s32 vm_UnitAddItem(u8 UNIT_ID, sptr IID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitAddItem(UNIT, IID);
  return 1;
}
