#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/item/item_record.h"

// an item by its place in ItemData, the first is 1. saves keep the number
void *ItemGetByIndex(s32 INDEX) {
  if (INDEX == 0) {
    return NULL;
  }
  return &lbl_80375484[INDEX - 1];
}
