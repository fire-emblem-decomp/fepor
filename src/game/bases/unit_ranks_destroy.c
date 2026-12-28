#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"

#ifdef __MWERKS__
void __dl__FPv(void *OBJ);
#endif

// inlined base-class destructor chain, each with its own null check
inline void dtor_base2(void **OBJ) {
  if (OBJ != NULL) {
    *OBJ = __vt__9V80299D84;
  }
}

inline void dtor_base1(void **OBJ) {
  if (OBJ != NULL) {
    *OBJ = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
    dtor_base2(OBJ);
  }
}

// the destructor of the window with the weapon ranks
void **UnitRanksDestroy(void **WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    *WINDOW = VTABLE_ADDRESS8028EBB8(__vt__9V8029B9B8);
    dtor_base1(WINDOW);
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
