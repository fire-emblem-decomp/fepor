#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lookup.h"

// script call UnitGetNext: the next unit of the same faction
u8 vm_UnitGetNext(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  Unit802BB9C4 *NEXT;

  if (UNIT == NULL) {
    return 0;
  }
  NEXT = UNIT->NEXT;
  if (NEXT) {
    return NEXT->ID;
  }
  return 0;
}
