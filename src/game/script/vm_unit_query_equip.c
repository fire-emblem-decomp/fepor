#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_stats.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// script call UnitQueryEquip
s32 vm_UnitQueryEquip(u8 UNIT_ID, s32 SLOT_INDEX) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  return UnitGetItemChecked(UNIT, SLOT_INDEX)->EQUIPPED != 0;
}
