#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"
#include "game/proto/ident_base.h"
#include "game/item/item_slot.h"

static inline void clear(ItemSlot *P) {
  P->ITEM = 0;
  P->USES = 0;
  P->EQUIPPED = 0;
  P->DROPS = 0;
  if (P->FORGED != 0) {
    ForgeRecordFree(FORGE_RECORDS_TABLE, P->FORGED);
    P->FORGED = 0;
  }
}

// puts a new item into a slot, named by its item id
s32 ItemSlotSetByIID(ItemSlot *SLOT, void *IID) {
  ItemRec *ITEM = IdentFind(IID);
  clear(SLOT);
  SLOT->ITEM = ITEM;
  SLOT->USES = ITEM->COMBAT[ITEM_MAX_USES];
  return 1;
}
