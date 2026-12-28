#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_record.h"

// script call UnitGetForce
u8 vm_UnitGetForce(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = UNIT_ID ? &lbl_802BB9C4[UNIT_ID - 1] : NULL;
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  return UNIT->GROUP->FACTION;
}
