#include "m2c/m2c_prelude.h"
#include "game/item/item_record.h"
#include "game/proto/system_functions.h"

// the constructor of an item
void ItemConstruct(void *arg0) {
  ItemRec *ITEM = arg0;
  ITEM->KINDS = 0;
  ITEM->flags = 0;
}
