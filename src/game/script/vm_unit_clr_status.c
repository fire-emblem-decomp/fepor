#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lookup.h"

// script call UnitClrStatus
u32 vm_UnitClrStatus(u8 UNIT_ID, u32 FLAGS) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UNIT->FLAGS &= ~FLAGS;
  return UNIT->FLAGS;
}
