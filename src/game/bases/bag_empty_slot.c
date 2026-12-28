#include "m2c/m2c_prelude.h"
#include "game/bases/bag_ids.h"
#include "game/proto/bases_functions.h"
#include "game/proto/unit_stats.h"

#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif

// the first empty slot of the halves the hand can go to, -1 when they are full
s16 BagEmptySlot(ItemMenu80164998 *BAG) {
  s8 FIRST;
  s8 i;
  s8 END;

  switch (BAG->HALVES & (BAG_WEAPONS | BAG_ITEMS)) {
  case BAG_WEAPONS:
    FIRST = 0;
    END = BAG_HALF;
    break;
  case BAG_ITEMS:
    FIRST = BAG_HALF;
    END = BAG_SLOTS;
    break;
  case BAG_WEAPONS | BAG_ITEMS:
    FIRST = 0;
    END = BAG_SLOTS;
    break;
  }
  for (i = FIRST; i < END; i++) {
    if (UnitGetItemChecked(BAG->UNIT, i)->ITEM == NULL) {
      break;
    }
  }
  return i < END ? i : -1;
}
