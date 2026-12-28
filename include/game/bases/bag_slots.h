// which slots of the bag the hand can go to. include it after the bag's class where there is one
#ifndef GAME_BAG_SLOTS_H
#define GAME_BAG_SLOTS_H
#include "game/bases/bag_ids.h"
#include "game/bases/bag_menu.h"
#include "game/proto/unit_stats.h"

// a slot counts when its half does and there is an item in it. with TAKES_EMPTY the first empty slot of a half counts too,
// that is
// where an item can be put
static inline u8 bag_takes_hand(ItemMenu80164998 *BAG, s16 SLOT) {
  ItemSlot *ITEM;

  if (SLOT >= 0 && SLOT <= 3 && !(BAG->HALVES & BAG_WEAPONS)) return 0;
  if (SLOT >= 4 && SLOT <= 7 && !(BAG->HALVES & BAG_ITEMS)) return 0;
  ITEM = UnitGetItemChecked(BAG->UNIT, (s32)SLOT);
  if (BAG->TAKES_EMPTY == 1 && ITEM->ITEM == NULL && (SLOT == 0 || SLOT == 4 || UnitGetItemChecked(BAG->UNIT, (s32)SLOT - 1)->ITEM != NULL)) return 1;
  return ITEM->ITEM != NULL;
}

#endif
