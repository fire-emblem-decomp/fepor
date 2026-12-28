#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// script call UnitSetAccAway
s32 vm_UnitSetAccAway(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  s32 I;
  if (UNIT == NULL || UNIT->PERSON == NULL) return 0;
  I = UnitGetEquipAccI(UNIT);
  if (I < 0) return -1;
  (&UNIT->ITEMS[4])[I].EQUIPPED = 0;
  return I + 4;
}
