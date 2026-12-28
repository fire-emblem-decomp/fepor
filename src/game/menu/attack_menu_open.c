#include "m2c/m2c_prelude.h"
#include "game/proto/menu.h"
#ifdef __MWERKS__
extern u8 lbl_8031C600[];
#else
#include "game/menu/item_menu_objects.h"
#endif

// opens the list of weapons to attack with
void AttackMenuOpen(Proc802B0BB8 *PARENT) {
  MenuOpen(&lbl_8031C600, PARENT, 0);
}
