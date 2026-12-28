#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"
#include "game/item/item_slot.h"

static inline s32 forge_power(ItemSlot *SLOT) {
  s8 RESULT;
  if (SLOT->FORGED == 0) {
    RESULT = 0;
  } else {
    RESULT = ForgeRecordGetMight(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return RESULT;
}

// the power of a weapon with its forge change, at least 1
u32 ItemSlotGetMight(ItemSlot *SLOT) {
  s32 RESULT;
  if (SLOT->ITEM == NULL) {
    return 0;
  }
  RESULT = SLOT->ITEM->COMBAT[ITEM_POWER] + (s8)forge_power(SLOT);
  if (RESULT < 1) {
    RESULT = 1;
  }
  return (u8)RESULT;
}
