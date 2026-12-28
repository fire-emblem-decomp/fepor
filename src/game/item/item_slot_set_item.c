#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"
#include "game/proto/item_functions_apart.h"

#include "game/item/item_slot.h"

// puts a new item into a slot
s32 ItemSlotSetItem(ItemSlot *SLOT, void *ITEM) {
  SLOT->ITEM = NULL;
  SLOT->USES = 0;
  SLOT->EQUIPPED = 0;
  SLOT->DROPS = 0;
  if (SLOT->FORGED) {
    ForgeRecordFree(FORGE_RECORDS_TABLE, SLOT->FORGED);
    SLOT->FORGED = 0;
  }
  SLOT->ITEM = ITEM;
  SLOT->USES = ((ItemRec *)ITEM)->COMBAT[ITEM_MAX_USES];
  return 1;
}
