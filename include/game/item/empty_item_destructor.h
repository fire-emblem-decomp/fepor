#ifndef GAME_EMPTY_ITEM_DESTRUCTOR_H
#define GAME_EMPTY_ITEM_DESTRUCTOR_H

#include "game/item/item_slot.h"

typedef struct Dtor802D4990 {
  struct Dtor802D4990 *NEXT;
  ItemSlot *(*DESTROY)(ItemSlot *, s16);
  ItemSlot *ITEM;
} Dtor802D4990;

PORT_C_BEGIN
extern Dtor802D4990 lbl_802D4990;
PORT_C_END

#endif
