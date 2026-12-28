#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"

// whether there is an item in the slot
u8 ItemSlotFilled(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL;
}
