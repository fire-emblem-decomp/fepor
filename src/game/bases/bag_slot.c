#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/unit_stats.h"
#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif

// a slot of the unit whose bag this is
ItemSlot *BagSlot(void *BAG, s32 SLOT) {
  return UnitGetItemChecked(((ItemMenu80164998 *)BAG)->UNIT, SLOT);
}
