// the convoy: 200 item slots, those without an ITEM are free. convoy_static_init.c constructs them at start up
#ifndef GAME_CONVOY_ITEMS_H
#define GAME_CONVOY_ITEMS_H

#include "game/item/item_slot.h"

#define CONVOY_SLOTS 200

PORT_C_BEGIN
extern ItemSlot CONVOY_ITEMS[CONVOY_SLOTS];
#ifndef __MWERKS__
// debug_menu.c has a declaration of its own for mwcc
void ConvoyPrint(ItemSlot *CONVOY);
#endif
PORT_C_END

// ConvoyFindFree where the original has it in place
static inline s32 convoy_free_slot(ItemSlot *CONVOY) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY[i].ITEM == NULL) {
      return i;
    }
  }
  return -1;
}

#endif
