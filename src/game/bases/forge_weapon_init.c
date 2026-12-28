#include "m2c/m2c_prelude.h"
#include "game/item/item_slot.h"
#include "game/map/game_state.h"
#include "game/proto/item.h"
#ifdef __MWERKS__
void __register_global_object(void *, void *, void *);
extern u8 lbl_8033BC60[];
#include "game/bases/forge_base_weapon.h"

// runs before main: makes the slot the forge keeps its weapon in
void ForgeWeaponInit(void) {
  __register_global_object(ItemSlotConstruct(&FORGE_BASE_WEAPON), ItemSlotDestroy, lbl_8033BC60);
}

PORT_CTOR_ENTRY static void *const ForgeWeaponInit__ctor = (void *)ForgeWeaponInit;

#else
#include "game/msl_array.h"

PORT_C_BEGIN
ItemSlot FORGE_BASE_WEAPON = {0};
PORT_C_END

static void destroy_forge_item(void *OBJECT, s32 FLAGS) {
  ItemSlotDestroy((ItemSlot *)OBJECT, (s16)FLAGS);
}

void ForgeWeaponInit(void) {
  static PortGlobalDestructor ENTRY;
  if (ENTRY.DESTROY == NULL) {
    __register_global_object(ItemSlotConstruct(&FORGE_BASE_WEAPON), destroy_forge_item, &ENTRY);
  }
}
#endif
