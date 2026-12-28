#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/item/item_slot.h"

#include "game/item/forge_records.h"

static inline s32 forge_weight(ItemSlot *SLOT) {
  s8 RESULT;
  if (SLOT->FORGED == 0) {
    RESULT = 0;
  } else {
    RESULT = ForgeRecordGetWeight(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return RESULT;
}

// the weight of a weapon with its forge change, at least 1
u8 ItemSlotGetWeight(ItemSlot *SLOT) {
  s32 RESULT;
  if (SLOT->ITEM == NULL) {
    return 0;
  }
  RESULT = SLOT->ITEM->COMBAT[ITEM_WEIGHT] - (s8)forge_weight(SLOT);
  if (RESULT < 1) {
    RESULT = 1;
  }
  return RESULT;
}
