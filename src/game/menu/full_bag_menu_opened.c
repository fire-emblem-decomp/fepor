#include "m2c/m2c_prelude.h"
#include "game/menu/item_menu_classes_cxx.h"
#include "game/menu/full_bag_unit.h"

#pragma cplusplus on
#include "game/menu/item_menu_class_functions.h"

// the menu of the full bag opens
extern "C" void FullBagMenuOpened(Menu80290490 *MODEL) {
  MODEL->UNIT = lbl_80375730;
}
