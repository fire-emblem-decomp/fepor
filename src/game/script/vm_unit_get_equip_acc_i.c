#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// script call UnitGetEquipAccI: the slot of the equipped accessory, 4 to 7
s32 vm_UnitGetEquipAccI(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  s8 V;

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  V = UnitGetEquipAccI(UNIT);
  if (V >= 0) {
    V += 4;
  }
  return V;
}
