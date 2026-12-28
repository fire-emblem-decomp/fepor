#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/unit_stats.h"
#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif

// the item the hand is on, NULL when it is on none
ItemSlot *BagSelected(void *WINDOW) {
  ItemMenu80164998 *BAG = (ItemMenu80164998 *)WINDOW;
  s16 SELECTED = (s16)BAG->SELECTED;
  if (SELECTED < 0 || SELECTED > 7) {
    return NULL;
  }
  return UnitGetItemChecked(BAG->UNIT, SELECTED);
}
