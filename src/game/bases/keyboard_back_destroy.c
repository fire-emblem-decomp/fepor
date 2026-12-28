#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/byte_pointer_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"

#ifdef __MWERKS__
extern "C" void __dl__FPv(void *BLOCK);
#define VTABLE_OF(OBJECT) (*(void **)(OBJECT))
#else
V802A25C0::~V802A25C0() = default;
#endif

// the destructor of the window behind the keyboard
extern "C" V802A25C0 *KeyboardBackDestroy(V802A25C0 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
#ifdef __MWERKS__
    VTABLE_OF(WINDOW) = STATIC_VTABLE(__vt__9V802A25C0);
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
      WINDOW->~V802A25C0();
    }
#endif
  }
  return WINDOW;
}
