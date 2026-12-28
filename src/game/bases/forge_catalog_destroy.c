#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/bases/text_grid_vtbl.h"
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of the window with a family's weapons
void **ForgeCatalogDestroy(void **WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    *WINDOW = lbl_8029B79C;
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
