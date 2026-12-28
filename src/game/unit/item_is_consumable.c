#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"

// 1 for a tool that is used up. UNIT isn't used
#ifdef __MWERKS__
s32 ItemIsConsumable(void *UNIT, void *ITEM_RECORD) {
  const ItemRec *ITEM = ITEM_RECORD;
  if ((ITEM->flags & ITEM_TOOL) == 0) {
    return 0;
  }
  return (ITEM->flags & ITEM_INFINITY) == 0;
}
#else
s32 ItemIsConsumable(void *UNIT, const ItemRec *ITEM) {
  return ITEM != NULL && (ITEM->flags & ITEM_TOOL) != 0 && (ITEM->flags & ITEM_INFINITY) == 0;
}
#endif
