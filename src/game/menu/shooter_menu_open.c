#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/menu.h"
#ifdef __MWERKS__
extern u8 lbl_8031C610[];
#else
#pragma cplusplus on
#include "game/menu/item_menu_class_functions.h"
#endif

// opens the menu of the shooter the unit stands on
PORT_C_ENTRY void ShooterMenuOpen(Proc802B0BB8 *PARENT) {
  MenuOpen(&lbl_8031C610, PARENT, 0);
}
