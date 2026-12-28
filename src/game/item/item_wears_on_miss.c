#include "m2c/m2c_prelude.h"
#include "game/item/item_record.h"
#include "game/proto/item_functions.h"

// 1 for items that lose a use on a miss too
u8 ItemWearsOnMiss(void *ITEM_DATA) {
  return (((const ItemRec *)ITEM_DATA)->flags & (ITEM_MAGIC | ITEM_STAFF | ITEM_TOOL | ITEM_LONGFAR)) != 0;
}
