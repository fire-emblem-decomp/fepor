#include "m2c/m2c_prelude.h"
#include "game/proto/unit_set_equip.h"
#include "game/proto/script_functions.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/unit_motion.h"

// script call UnitSetEquip
s32 vm_UnitSetEquip(u8 UNIT_ID, s32 SLOT_INDEX) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitSetEquip(UNIT, SLOT_INDEX);
  if (SLOT_INDEX >= 0 && SLOT_INDEX <= 3) {
    MuBlendOpen(UNIT, 0, 4, 0);
  }
  return 1;
}
