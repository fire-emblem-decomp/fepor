#ifndef GAME_PROTO_ITEM_ACCESSORS_H
#define GAME_PROTO_ITEM_ACCESSORS_H

#include "game/item/item_slot.h"

PORT_C_ENTRY u16 ItemGetWorth(const ItemSlot *SLOT);
PORT_C_ENTRY char *ItemGetName(const ItemRec *ITEM);

#endif
