#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/bases_functions.h"
#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif

// closes the gaps an item left in the bag
void BagCloseGaps(void *WINDOW) {
  ItemMenu80164998 *BAG = (ItemMenu80164998 *)WINDOW;
  if (BAG->UNIT) {
    UnitCloseItemGaps(BAG->UNIT);
  }
}
