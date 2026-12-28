#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/menu.h"
#ifdef __MWERKS__
extern u8 lbl_8031C698[];
#else
#pragma cplusplus on
#include "game/menu/item_menu_class_functions.h"
#endif

// opens the menu of what a hammerne staff can repair
PORT_C_ENTRY void HammerneMenuOpen(Proc802B0BB8 *PARENT) {
  MenuOpen(&lbl_8031C698, PARENT, 0);
}
