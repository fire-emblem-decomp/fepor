#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/map/map_overlay_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/menu/window_record.h"

#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of the plain window of one colour
void *MapOverlayDestroy(Win8029C298 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
    WINDOW->VT = lbl_8029C248;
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
