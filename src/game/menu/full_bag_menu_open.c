#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/menu.h"
#include "game/menu/full_bag_unit.h"

#ifdef __MWERKS__
extern u8 lbl_8031C6C0[];
#else
#pragma cplusplus on
#include "game/menu/item_menu_class_functions.h"
#endif

// opens the menu of the full bag
PORT_C_ENTRY void FullBagMenuOpen(Proc802B0BB8 *PARENT) {
  UnitNoteBeastAccessory(lbl_80375730);
  MenuOpen(&lbl_8031C6C0, PARENT, 0);
}
