#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"

#pragma use_lmw_stmw on

static inline u8 add_item(ItemSlot *CONVOY, ItemSlot *ITEM) {
  s32 SLOT;

  ITEM->EQUIPPED = 0;
  SLOT = convoy_free_slot(CONVOY);
  if (SLOT < 0) {
    return 0;
  }
  ItemAssign(&CONVOY[SLOT], ITEM);
  return 1;
}

// puts an item into the convoy. a full one throws its cheapest item away for it
void ConvoyAddOrReplace(ItemSlot *CONVOY, ItemSlot *ITEM) {
  s32 i;
  s32 CHEAPEST;
  s32 LOWEST;
  ItemSlot *SLOT;

  if (!add_item(CONVOY, ITEM)) {
    LOWEST = 999999;
    CHEAPEST = -1;
    SLOT = CONVOY;
    for (i = 0; i < CONVOY_SLOTS; i++, SLOT++) {
      if (SLOT->ITEM != NULL) {
        s32 VALUE = UnitItemGetValuation(SLOT);
        if (LOWEST > VALUE) {
          LOWEST = VALUE;
          CHEAPEST = i;
        }
      }
    }
    ItemSlotClear(&CONVOY[CHEAPEST]);
    add_item(CONVOY, ITEM);
  }
}
