#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/menu/window_record.h"

#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of the window with the skills of a unit
void *BaseSkillListDelete(Win8029C298 *WINDOW, s16 FREE) {
  if (WINDOW != NULL) {
    WINDOW->VT = __vt__9V8029F56C;
    if (WINDOW != NULL) {
      WINDOW->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW != NULL) {
        WINDOW->VT = __vt__9V80299D84;
      }
    }
    if (FREE > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
