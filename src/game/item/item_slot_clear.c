#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"

#include "game/item/item_slot.h"

// empties a slot. a forged weapon gives its forge record back
void ItemSlotClear(ItemSlot *SLOT) {
  SLOT->ITEM = NULL;
  SLOT->USES = 0;
  SLOT->EQUIPPED = 0;
  SLOT->DROPS = 0;
  if (SLOT->FORGED) {
    ForgeRecordFree(FORGE_RECORDS_TABLE, SLOT->FORGED);
    SLOT->FORGED = 0;
  }
}
