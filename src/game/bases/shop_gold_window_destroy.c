#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/menu/window_record.h"

#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of the shops' window with price, gold and stock
void *ShopGoldWindowDestroy(Win8029C298 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
    WINDOW->VT = STATIC_VTABLE(__vt__9V802A031C);
    if (WINDOW != NULL) {
      WINDOW->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW != NULL) {
        WINDOW->VT = __vt__9V80299D84;
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
