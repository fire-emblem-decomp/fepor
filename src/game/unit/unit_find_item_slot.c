#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

// the slot of the unit that holds an item, the last one when there are several, -1 without one. weapons and staves are in the
// first four slots, everything else in the last four
s8 UnitFindItemSlot(Unit802BB9C4 *UNIT, void *WANTED) {
  s32 i;

  if (((ItemRec *)WANTED)->flags & (ITEM_WEAPON | ITEM_STAFF)) {
    for (i = 3; i >= 0; i--) {
      void *ITEM = UnitGetItem(UNIT, i)->ITEM;
      if (ITEM != NULL && ITEM == WANTED) {
        return i;
      }
    }
  } else {
    if (UNIT->ITEMS[7].ITEM != NULL && UNIT->ITEMS[7].ITEM == WANTED) return 7;
    if (UNIT->ITEMS[6].ITEM != NULL && UNIT->ITEMS[6].ITEM == WANTED) return 6;
    if (UNIT->ITEMS[5].ITEM != NULL && UNIT->ITEMS[5].ITEM == WANTED) return 5;
    if (UNIT->ITEMS[4].ITEM != NULL && UNIT->ITEMS[4].ITEM == WANTED) return 4;
  }
  return -1;
}
