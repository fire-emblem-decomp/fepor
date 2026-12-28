// one eight-byte item slot: a pointer to the item record, the remaining uses, and a flag byte. units keep eight of them
// (ITEMS, FLAG1 is the equipped flag), the convoy and the empty slot at lbl_803754B8 use the same layout.
// the slot is a class in the game (ItemAssign copies one, ItemSlotDestroy clears one and is the global's destructor)
#ifndef GAME_ITEM_SLOT_H
#define GAME_ITEM_SLOT_H

#include "game/item/item_record.h"

typedef struct ItemSlot {
  ItemRec *ITEM;
  u8 USES;
  u8 EQUIPPED : 1;
  u8 DROPS : 1;
  u8 FORGED : 6;
  u8 PAD6[2];
} ItemSlot;
PORT_LAYOUT(ItemSlot_layout, sizeof(ItemSlot) == 8)

#endif
