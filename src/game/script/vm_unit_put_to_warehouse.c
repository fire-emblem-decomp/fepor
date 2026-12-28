#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// script call UnitPutToWarehouse and UnitItemSendtoWarehouseAll: sends every item to the convoy
s32 vm_UnitPutToWarehouse(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  ItemSlot *SLOT;
  s32 i;

  if (UNIT == NULL || UNIT->PERSON == 0) {
    return 0;
  }
  for (i = 0; i < 8; i++) {
    SLOT = UnitGetItemChecked(UNIT, i);
    if (SLOT != NULL && SLOT->ITEM != NULL) {
      ConvoyAddOrReplace(CONVOY_ITEMS, SLOT);
      ItemSlotClear(SLOT);
    }
  }
  UnitCloseItemGaps(UNIT);
  return 1;
}
