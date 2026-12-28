#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/unit_functions.h"

#include "game/unit/unit_record.h"
#ifdef __MWERKS__
void __destroy_arr(void *, void (*)(void *, s32), s32, s32);
void ItemSlotDestroy(void *, s32);
#else
#include "game/item/item_slot_runtime.h"
#endif
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of a unit, which empties its item slots. each class it is built from checks the pointer again
// the destructor of a unit, which empties its item slots. each class it is built from checks the pointer again
// the destructor of a unit, which empties its item slots. each class it is built from checks the pointer again
void *UnitDestroy(void *arg0, s32 arg1) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)arg0;
  if (arg0 != NULL) {
    if (arg0 != NULL) {
      if (arg0 != NULL) {
        if (arg0 != NULL) {
          if (arg0 != NULL) {
            if (arg0 != NULL) {
              if (arg0 != NULL) {
#ifdef __MWERKS__
                __destroy_arr(&UNIT->ITEMS[4], ItemSlotDestroy, sizeof(ItemSlot), 4);
                __destroy_arr(UNIT->ITEMS, ItemSlotDestroy, sizeof(ItemSlot), 4);
#else
                port_rt_destroy_arr(UNIT->ITEMS, port_destroy_item_slot, sizeof(ItemSlot), 8);
#endif
              }
            }
          }
        }
      }
    }
    if ((s16)arg1 > 0) {
      __dl__FPv(arg0);
    }
  }
  return arg0;
}
