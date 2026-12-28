#include "m2c/m2c_prelude.h"
#include "game/bases/bag_ids.h"
#include "game/item/item_slot.h"
#include "game/proto/unit_stats.h"
#include "game/proto/bases_functions.h"
#include "game/bases/bag_menu.h"
#ifndef __MWERKS__
// the host reads the window class, so the unit is c++ there
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#endif

// the first empty slot of the half for weapons and staves, -1 when it is full
s16 BagEmptyWeaponSlot(void *WINDOW) {
  ItemMenu80164998 *BAG = (ItemMenu80164998 *)WINDOW;
  s8 i;
  for (i = 0; i < BAG_HALF; i++) {
    if (UnitGetItemChecked(BAG->UNIT, i)->ITEM == NULL) break;
  }
  return i < BAG_HALF ? i : -1;
}
