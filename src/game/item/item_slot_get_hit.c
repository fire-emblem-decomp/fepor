#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"

#include "game/item/item_slot.h"

static inline s8 forge_hit(ItemSlot *SLOT) {
  if (SLOT->FORGED == 0) {
    return 0;
  }
  return ForgeRecordGetHit(FORGE_RECORDS_TABLE, SLOT->FORGED);
}

// the hit rate of a weapon, 5 more for each step of its forging
u8 ItemSlotGetHit(ItemSlot *SLOT) {
  s32 RESULT;
  if (SLOT->ITEM == NULL) {
    return 0;
  }
  RESULT = SLOT->ITEM->COMBAT[ITEM_HIT] + forge_hit(SLOT) * 5;
  if (RESULT < 1) {
    RESULT = 1;
  }
  return RESULT;
}
