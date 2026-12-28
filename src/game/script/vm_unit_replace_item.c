#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"

// script call UnitReplaceItem
s32 vm_UnitReplaceItem(u8 UNIT_ID, s32 SLOT_INDEX, sptr IID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  ItemSlotSetByIID(UnitGetItemChecked(UNIT, SLOT_INDEX), (void *)IID);
  return 1;
}
