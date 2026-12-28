#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/item.h"

// script call UnitItemGetValuation
s32 vm_UnitItemGetValuation(u8 UNIT_ID, s32 SLOT_INDEX) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  ItemSlot *ITEM;

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  ITEM = UnitGetItemChecked(UNIT, SLOT_INDEX);
  if (ITEM->ITEM == NULL) {
    return 0;
  }
  return UnitItemGetValuation(ITEM);
}
