#include "m2c/m2c_prelude.h"
#include "game/item/forge_records.h"
#include "game/proto/forge_record_get_name.h"
#include "game/proto/item_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"

#include "game/item/item_slot.h"

static inline u8 has_name(ItemSlot *SLOT) {
  if (SLOT->FORGED) {
    return *ForgeRecordGetName(FORGE_RECORDS_TABLE, SLOT->FORGED) != 0;
  }
  return 0;
}

// the name of an item: the one its owner gave a forged weapon, else the item's text
char *ItemSlotGetName(ItemSlot *SLOT) {
  ItemRec *ITEM;

  if (SLOT->ITEM == NULL) {
    return NULL;
  }
  if (!has_name(SLOT)) {
    ITEM = SLOT->ITEM;
    if (IdentFind(ITEM->KEY) != 0) {
      return MessageGet(ITEM->KEY);
    }
    return ITEM->name;
  }
  return ForgeRecordGetName(FORGE_RECORDS_TABLE, SLOT->FORGED);
}
