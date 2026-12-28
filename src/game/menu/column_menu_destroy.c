#include "m2c/m2c_prelude.h"
#include "game/menu/framed_menu_vtbl.h"
#include "game/native_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/menu/framed_menu_classes.h"

#ifdef __MWERKS__
void __dl__FPv(void *);

// the destructor of the menu in columns
void *ColumnMenuDestroy(void *MENU, s16 FLAGS) {
  if (MENU != NULL) {
    ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(lbl_8029C048);
    if (MENU != NULL) {
      ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    }
    if (FLAGS > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#else
#pragma cplusplus on
#include "game/menu/menu_prompts.h"

PORT_C_ENTRY Menu8029C048 *ColumnMenuDestroy(Menu8029C048 *MODEL, s16 FLAGS) {
  if (MODEL != NULL) {
    if (FLAGS > 0) delete MODEL;
    else MODEL->~Menu8029C048();
  }
  return MODEL;
}
#endif
