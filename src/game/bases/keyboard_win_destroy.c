#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"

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

// the destructor of the keyboard
extern "C" Ctor801D00F4 *KeyboardWinDestroy(Ctor801D00F4 *KEYBOARD, s16 FLAGS) {
  if (KEYBOARD != NULL) {
#ifdef __MWERKS__
    VTABLE_OF(KEYBOARD) = VTABLE_ADDRESS8028EBB8(__vt__12Ctor801D00F4);
    destroy_arrow(&KEYBOARD->DOWN_ARROW);
    destroy_arrow(&KEYBOARD->UP_ARROW);
    if (KEYBOARD != NULL) {
      VTABLE_OF(KEYBOARD) = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (KEYBOARD != NULL) {
        VTABLE_OF(KEYBOARD) = __vt__9V80299D84;
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(KEYBOARD);
    }
#else
    if (FLAGS > 0) {
      delete KEYBOARD;
    } else {
      KEYBOARD->~Ctor801D00F4();
    }
#endif
  }
  return KEYBOARD;
}
