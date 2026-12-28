#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"

// the first free slot, -1 when the convoy is full
s32 ConvoyFindFree(ItemSlot *CONVOY) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY[i].ITEM == NULL) {
      return i;
    }
  }
  return -1;
}
