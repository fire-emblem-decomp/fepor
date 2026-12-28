#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/bases/bases_report_window.h"

#ifdef __MWERKS__
extern "C" void __dl__FPv(void *BLOCK);
#define VTABLE_OF(OBJECT) (*(void **)(OBJECT))

static inline void destroy_arrow(V8029F5E0 *ARROW) {
  if (ARROW != NULL) {
    VTABLE_OF(ARROW) = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
    ARROW->V2();
  }
}
#endif

// the destructor of the report window
extern "C" Ctor801D6884 *ReportWinDestroy(Ctor801D6884 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
#ifdef __MWERKS__
    VTABLE_OF(WINDOW) = VTABLE_ADDRESS_8028EBE0(__vt__12Ctor801D6884);
    destroy_arrow(&WINDOW->DOWN_ARROW);
    destroy_arrow(&WINDOW->UP_ARROW);
    if (WINDOW != NULL) {
      VTABLE_OF(WINDOW) = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW != NULL) {
        VTABLE_OF(WINDOW) = __vt__9V80299D84;
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(WINDOW);
    }
#else
    if (FLAGS > 0) {
      delete WINDOW;
    } else {
      WINDOW->~Ctor801D6884();
    }
#endif
  }
  return WINDOW;
}
