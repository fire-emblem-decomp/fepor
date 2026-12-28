#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of the window with the weapon families
void **ForgeFamilyDestroy(void **WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    *WINDOW = VTABLE_ADDRESS_8028EBE0(lbl_8029B7D8);
    if (WINDOW != NULL) {
      *WINDOW = VTABLE_ADDRESS_8028E1BC(__vt__9V8029B814);
      if (WINDOW != NULL) {
        *WINDOW = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
        if (WINDOW != NULL) {
          *WINDOW = __vt__9V80299D84;
        }
      }
    }
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
