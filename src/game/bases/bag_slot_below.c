#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif
#include "game/bases/bag_slots.h"

// the first slot from START on that the hand can go to, -1 for none
s16 BagSlotBelow(ItemMenu80164998 *BAG, s16 START) {
  if (START < 0) START = 0;
  for (; START < BAG_SLOTS; START++) {
    if (bag_takes_hand(BAG, START)) break;
  }
  return START < BAG_SLOTS ? START : -1;
}
