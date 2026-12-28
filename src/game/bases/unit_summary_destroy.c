#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/proto/GActor.h"
#ifdef __MWERKS__
void __dl__FPv(void *);

// the window as its destructor sees it, with the table of the class it is just then
typedef struct MenuObject80139C78 {
  void *TABLE;
  u8 PAD4[0x4C];
  void *MODEL;
} MenuObject80139C78;

// the destructor of the window with the summary of a unit. the copy of the model goes with it
PORT_C_ENTRY MenuObject80139C78 *UnitSummaryDestroy(MenuObject80139C78 *WINDOW, s16 DELETES) {
  if (WINDOW) {
    WINDOW->TABLE = VTABLE_ADDRESS_8028EBE0(__vt__9V8029BA44);
    if (WINDOW->MODEL) ActorDelete(WINDOW->MODEL);
    if (WINDOW) {
      WINDOW->TABLE = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW) {
        WINDOW->TABLE = __vt__9V80299D84;
      }
    }
    if (DELETES > 0) __dl__FPv(WINDOW);
  }
  return WINDOW;
}

#endif
