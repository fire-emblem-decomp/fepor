#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"

void ConvoyClear(ItemSlot *CONVOY) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    ItemSlotClear(&CONVOY[i]);
  }
}
