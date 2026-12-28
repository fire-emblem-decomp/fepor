#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

// the id of the person a unit can have a support with, 0 at the end
s32 UnitGetSupportPartner(Unit802BB9C4 *UNIT, s32 PARTNER) {
  const Unit802BB9C4SupportTable *TABLE = PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS);
  return (s32)PORT_RD32(u32, TABLE->E[PARTNER].ID);
}
