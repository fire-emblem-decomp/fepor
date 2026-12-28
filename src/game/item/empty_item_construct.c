#include "m2c/m2c_prelude.h"
#include "game/item/empty_item_destructor.h"
#include "game/proto/item.h"
#include "game/item/item_slot.h"
#include "game/map/game_state.h"
#include "game/battle/empty_weapon_slot.h"

#ifdef __MWERKS__
void __register_global_object(void *, void *, void *);
#else
#include "game/item/item_slot_runtime.h"
#endif

#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"

// makes the empty item slot before main runs. functions that find nothing return it
void EmptyItemConstruct(void) {
  lbl_803754B8.FORGED = 0;
  lbl_803754B8.ITEM = NULL;
  lbl_803754B8.EQUIPPED = 0;
  lbl_803754B8.USES = 0;
  lbl_803754B8.DROPS = 0;
  if (lbl_803754B8.FORGED != 0) {
    ForgeRecordFree(FORGE_RECORDS_TABLE, lbl_803754B8.FORGED);
    lbl_803754B8.FORGED = 0;
  }
#ifdef __MWERKS__
  __register_global_object(&lbl_803754B8, ItemSlotDestroy, &lbl_802D4990);
#else
  port_rt_register_global_object(&lbl_803754B8, port_destroy_item_slot);
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const EmptyItemConstruct__ctor = (void *)EmptyItemConstruct;
