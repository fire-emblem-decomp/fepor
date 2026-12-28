#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"
#include "game/item/item_record.h"
#include "game/proto/item_accessors.h"

PORT_LAYOUT(ItemNameLayout, sizeof(ItemRec) == 0x48 && PORT_OFFSET(ItemRec, name) == 0 &&
  PORT_OFFSET(ItemRec, KEY) == 4)

// the name of an item, or its id when there is no such text
char *ItemGetName(const ItemRec *OBJECT)
{
  const ItemRec *ITEM = OBJECT;
  if (IdentFind(ITEM->KEY) != NULL) {
    return MessageGet(ITEM->KEY);
  }
  return ITEM->name;
}
