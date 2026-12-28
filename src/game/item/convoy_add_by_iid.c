#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"

// puts a new item into the convoy, named by its id. returns 0 when there is no room
s32 ConvoyAddByIID(ItemSlot *CONVOY, char *IID) {
  ItemSlot ITEM;
  s32 SLOT;
  s32 RESULT;

  ItemSlotConstruct(&ITEM);
  ItemSlotSetByIID(&ITEM, IID);
  ITEM.EQUIPPED = 0;
  SLOT = convoy_free_slot(CONVOY);
  if (SLOT < 0) {
    RESULT = 0;
  } else {
    ItemAssign(&CONVOY[SLOT], &ITEM);
    RESULT = 1;
  }
  ItemSlotDestroy(&ITEM, -1);
  return RESULT;
}
