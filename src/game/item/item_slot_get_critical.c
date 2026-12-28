#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/item/item_slot.h"

#include "game/item/forge_records.h"

static inline s32 forge_critical(ItemSlot *SLOT) {
  s8 RESULT;
  if (SLOT->FORGED == 0) {
    RESULT = 0;
  } else {
    RESULT = ForgeRecordGetCritical(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return RESULT;
}

// the critical rate of a weapon, 3 more for each step of its forging
u8 ItemSlotGetCritical(ItemSlot *SLOT) {
  s32 RESULT;
  if (SLOT->ITEM == NULL) {
    return 0;
  }
  RESULT = SLOT->ITEM->COMBAT[ITEM_CRITICAL] + (s8)forge_critical(SLOT) * 3;
  if (RESULT < 0) {
    RESULT = 0;
  }
  return RESULT;
}
