#include "m2c/m2c_prelude.h"
#include "game/proto/unit_stats.h"
#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif
#include "game/bases/bag_slots.h"

// gives the bag a unit and puts the hand on the first slot it can go to
PORT_C_ENTRY void BagSetUnit(ItemMenu80164998 *BAG, void *UNIT) {
  s16 i;

  BAG->UNIT = (Unit802BB9C4 *)UNIT;
  for (i = 0; i < BAG_SLOTS; i++) {
    if (bag_takes_hand(BAG, i)) break;
  }
  BAG->SELECTED = i < BAG_SLOTS ? i : -1;
}
