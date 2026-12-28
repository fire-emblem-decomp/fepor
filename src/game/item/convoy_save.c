#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"

void ConvoySave(ItemSlot *CONVOY, void *SAVE) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    ItemSave(&CONVOY[i], SAVE);
  }
}
