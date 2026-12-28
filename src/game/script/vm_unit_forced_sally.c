#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// script call UnitForcedSally: the unit has to be deployed in the next chapter
s32 vm_UnitForcedSally(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  switch (UNIT->GROUP->FACTION) {
  case 0:
  case 5:
    UNIT->FLAGS |= 0x10000;
    break;
  }
  return 1;
}
