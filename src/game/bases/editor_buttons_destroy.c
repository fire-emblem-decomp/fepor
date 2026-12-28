#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/proto/bases_functions_apart.h"

#ifdef __MWERKS__
extern "C" void __dl__FPv(void *BLOCK);
#define VTABLE_OF(OBJECT) (*(void **)(OBJECT))
#else
Win801D2650::~Win801D2650() = default;

void *Win801D2650::operator new(PORT_SIZE_T SIZE) throw() { return __nw__FUl(SIZE); }

void Win801D2650::operator delete(void *WINDOW) throw() { __dl__FPv(WINDOW); }
#endif

// the destructor of the buttons
extern "C" Win801D2650 *EditorButtonsDestroy(Win801D2650 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
#ifdef __MWERKS__
    VTABLE_OF(WINDOW) = VTABLE_ADDRESS_8028EBE0(__vt__11Win801D2650);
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
      WINDOW->~Win801D2650();
    }
#endif
  }
  return WINDOW;
}
