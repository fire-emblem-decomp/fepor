#include "m2c/m2c_prelude.h"
#include "game/item/item_record.h"
#include "game/proto/item_functions.h"

s32 ItemGetMaxRange(void *ITEM_DATA) {
  return ((const ItemRec *)ITEM_DATA)->COMBAT[ITEM_MAX_RANGE];
}
