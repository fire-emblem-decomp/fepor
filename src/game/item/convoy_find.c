#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"

s32 ConvoyFind(ItemSlot *CONVOY, ItemRec *ITEM) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY[i].ITEM == ITEM) {
      return i;
    }
  }
  return -1;
}
