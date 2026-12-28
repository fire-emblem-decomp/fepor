#include "m2c/m2c_prelude.h"
#include "game/proto/menu.h"
#ifdef __MWERKS__
extern u8 lbl_8031C630[];
#else
#include "game/menu/item_menu_objects.h"
#endif

// opens the bag of the unit
void ItemMenuOpen(Proc802B0BB8 *PARENT) {
  MenuOpen(&lbl_8031C630, PARENT, 0);
}
