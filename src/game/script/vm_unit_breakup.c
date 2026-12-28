#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/unit_breakup.h"

// script call UnitBreakup: puts down the unit that is carried, named by itself or by its carrier. both can act again
s32 vm_UnitBreakup(u8 UNIT_ID) {
  Unit802BB9C4 *PASSENGER;
  Unit802BB9C4 *CARRIER = unit_by_id(UNIT_ID);
  if (CARRIER == NULL || CARRIER->PERSON == NULL) return 0;
  if (CARRIER->FLAGS & UNIT_CARRIED) CARRIER = CARRIER->LINK;
  PASSENGER = CARRIER->LINK;
  UnitBreakup(CARRIER, CARRIER->UX, CARRIER->UY);
  CARRIER->FLAGS &= ~UNIT_ACTED;
  PASSENGER->FLAGS &= ~UNIT_ACTED;
  return 1;
}
