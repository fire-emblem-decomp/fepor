#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

void ConvoyRemove(ItemSlot *CONVOY, s32 SLOT) {
  ItemSlotClear(&CONVOY[SLOT]);
}
