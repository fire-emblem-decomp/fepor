#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/system_functions.h"
#include "game/item/item_slot.h"
#include "game/map/map_objects_list.h"
#include "game/system/destructor_chain.h"
#include "game/map/game_state.h"
#include "game/proto/item.h"
extern s8 lbl_80375C88;
#ifdef __MWERKS__
extern u8 lbl_80375C8C[8];
void __register_global_object(void *, void *, void *);
#define ITEM_SLOT ((ItemSlot *)lbl_80375C8C)
#else
#include "game/item/item_slot_runtime.h"
extern ItemSlot lbl_80375C8C;
#define ITEM_SLOT (&lbl_80375C8C)
#endif

// the weapon of a shooter on the map with the shots it has left, in a slot that is only for this
void *MapShooterWeapon(void *SHOOTER) {
  const EvEntry80335B58 *EVENT = (const EvEntry80335B58 *)SHOOTER;
  if (!lbl_80375C88) {
#ifdef __MWERKS__
    __register_global_object(ItemSlotConstruct(ITEM_SLOT), ItemSlotDestroy, &lbl_80335DDC);
#else
    port_rt_register_global_object(ItemSlotConstruct(ITEM_SLOT), port_destroy_item_slot);
#endif
    lbl_80375C88 = 1;
  }
  ItemSlotSetItem(ITEM_SLOT, ItemGetByIndex(EVENT->ITEM));
  ItemSlotSetUses(ITEM_SLOT, EVENT->SHOTS);
  return ITEM_SLOT;
}
