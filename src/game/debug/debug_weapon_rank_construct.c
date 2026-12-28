#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/debug/weapon_rank_vtbl.h"

// makes a row of the weapon ranks in the debug menu
void DebugWeaponRankConstruct(void **ITEM) {
  *ITEM = lbl_8028E4B4;
  *ITEM = (u8 *)MENU_VTABLE8028E500(lbl_8029447C);
}
