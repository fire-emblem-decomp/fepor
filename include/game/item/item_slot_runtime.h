#ifndef GAME_ITEM_SLOT_RUNTIME_H
#define GAME_ITEM_SLOT_RUNTIME_H

#ifndef __MWERKS__
#include "game/item/item_slot.h"
#include "m2c/port_runtime.h"

PORT_C_BEGIN
ItemSlot *ItemSlotConstruct(ItemSlot *SLOT);
ItemSlot *ItemSlotDestroy(ItemSlot *SLOT, s16 FLAGS);
PORT_C_END

static inline void port_construct_item_slot(void *OBJECT) {
  ItemSlotConstruct((ItemSlot *)OBJECT);
}

static inline void port_destroy_item_slot(void *OBJECT) {
  ItemSlotDestroy((ItemSlot *)OBJECT, -1);
}
#endif

#endif
