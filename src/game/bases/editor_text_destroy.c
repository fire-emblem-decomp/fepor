#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/proto/editor_text.h"

#ifdef __MWERKS__
extern "C" void __dl__FPv(void *BLOCK);
#define VTABLE_OF(OBJECT) (*(void **)(OBJECT))
#else
Menu801D05F0::~Menu801D05F0() = default;
#endif

// the destructor of the text window
extern "C" Menu801D05F0 *EditorTextDestroy(Menu801D05F0 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
#ifdef __MWERKS__
    VTABLE_OF(WINDOW) = VTABLE_ADDRESS8028EBB8(__vt__12Menu801D05F0);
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
      WINDOW->~Menu801D05F0();
    }
#endif
  }
  return WINDOW;
}
