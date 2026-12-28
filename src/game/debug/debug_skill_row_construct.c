#include "m2c/m2c_prelude.h"
#include "game/menu/menu_vtables.h"
#include "game/proto/debug_functions.h"
#include "game/menu/menu_item_vtbl.h"
#ifdef __MWERKS__
extern u8 lbl_802944C8[];
#endif

// makes a row of the skill list in the debug menu, a vtable is all it has
void DebugSkillRowConstruct(void **ITEM) {
  *ITEM = lbl_8028E4B4;
  *ITEM = MENU_VTABLE8028E500(lbl_802944C8);
}
