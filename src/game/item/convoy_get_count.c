#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions_apart.h"

// how many items are in the convoy
s32 ConvoyGetCount(ItemSlot *CONVOY) {
  s32 COUNT = 0;
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY[i].ITEM != NULL) {
      COUNT++;
    }
  }
  return COUNT;
}
