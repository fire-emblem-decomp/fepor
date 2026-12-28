#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"

// script call UnitItemSetDrop: the unit drops the item when it falls. only one slot can have the mark
u8 vm_UnitItemSetDrop(u8 UNIT_ID, s32 SLOT_INDEX) {
  Unit802BB9C4 *UNIT;
  s32 i;
  ItemSlot *ITEM;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  for (i = 0; i < 8; i++) {
    ITEM = UnitGetItemChecked(UNIT, i);
    if (ITEM->ITEM != NULL && ITEM->DROPS && i != SLOT_INDEX) {
      return 0;
    }
  }
  ITEM = UnitGetItemChecked(UNIT, SLOT_INDEX);
  if (ITEM->ITEM == NULL) {
    return 0;
  }
  ITEM->DROPS = 1;
  return 1;
}
