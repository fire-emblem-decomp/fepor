#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"
#include "game/unit/unit_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

// script call UnitQueryPID: 1 when the unit is that person
u8 vm_UnitQueryPID(u8 UNIT_ID, void *PID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL) {
    return 0;
  }
  {
    Unit802BB9C4Person *V = UNIT->PERSON;
    return V == PersonGetByPID(PID);
  }
}
