#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/unit/unit_record.h"

// the filter of the unit list in the support screen: whether a unit can support anybody
s32 UnitHasSupports(void *UNIT) {
  return PORT_ADDR32(PORT_PTR(Unit802BB9C4SupportTable, ((Unit802BB9C4 *)UNIT)->PERSON->SUPPORTS)) != 0;
}
