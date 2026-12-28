#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"

// puts a copy of an item into the convoy. returns 0 when there is no room
s32 ConvoyAdd(ItemSlot *CONVOY, ItemSlot *ITEM) {
  s32 SLOT;

  ITEM->EQUIPPED = 0;
  SLOT = convoy_free_slot(CONVOY);
  if (SLOT < 0) {
    return 0;
  }
  ItemAssign(&CONVOY[SLOT], ITEM);
  return 1;
}
