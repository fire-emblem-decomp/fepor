#include "m2c/m2c_prelude.h"
#include "game/item/item_record.h"
#include "game/item/item_slot.h"
#include "game/proto/item_accessors.h"

PORT_LAYOUT(ItemPriceLayout, sizeof(ItemSlot) == 8 && PORT_OFFSET(ItemSlot, ITEM) == 0 &&
  PORT_OFFSET(ItemSlot, USES) == 4 && sizeof(ItemRec) == 0x48 && PORT_OFFSET(ItemRec, PRICE) == 0x10)

// what an item is worth: its price for each use it still has
u16 ItemGetWorth(const ItemSlot *SLOT)
{
  const ItemSlot *ITEM_SLOT = SLOT;
  u16 PRICE = 0;
  if (ITEM_SLOT->ITEM != NULL) {
    PRICE = ITEM_SLOT->ITEM->PRICE;
  }
  return PRICE * ITEM_SLOT->USES;
}
