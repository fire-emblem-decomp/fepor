#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/game_new.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"

#ifdef __MWERKS__
void __destroy_arr(void *, void *, u32, u32);
void __dl__FPv(void *);
#else
#include "game/item/item_slot_runtime.h"
#endif

// the destructor of the convoy
void *ConvoyDestroy(void *CONVOY, s32 FREE) {
  if (CONVOY != NULL) {
#ifdef __MWERKS__
    __destroy_arr(CONVOY, ItemSlotDestroy, sizeof(ItemSlot), CONVOY_SLOTS);
#else
    port_rt_destroy_arr(CONVOY, port_destroy_item_slot, sizeof(ItemSlot), CONVOY_SLOTS);
#endif
    if ((s16)FREE > 0) {
      __dl__FPv(CONVOY);
    }
  }
  return CONVOY;
}
