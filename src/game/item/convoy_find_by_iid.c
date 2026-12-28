#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/system_functions.h"
#include "game/proto/item_functions.h"

static inline s32 slot_of(const ItemSlot *CONVOY, const ItemRec *ITEM) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    const ItemRec *STORED = CONVOY[i].ITEM;
    if (STORED == ITEM) {
      return i;
    }
  }
  return -1;
}

// the slot of an item named by its id, -1 when the convoy has none
s32 ConvoyFindByIID(ItemSlot *CONVOY, const char *IID) {
  return slot_of(CONVOY, (const ItemRec *)ItemGetByIID(IID));
}
