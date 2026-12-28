#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"

#include "game/item/item_slot.h"

// sets the uses that are left and empties the slot at 0. returns 1 when it did
s32 ItemSlotSetUses(ItemSlot *SLOT, u8 USES) {
  SLOT->USES = USES;
  if (SLOT->USES == 0) {
    SLOT->ITEM = NULL;
    SLOT->USES = 0;
    SLOT->EQUIPPED = 0;
    SLOT->DROPS = 0;
    if (SLOT->FORGED) {
      ForgeRecordFree(FORGE_RECORDS_TABLE, SLOT->FORGED);
      SLOT->FORGED = 0;
    }
    return 1;
  }
  return 0;
}
