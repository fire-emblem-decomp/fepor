#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"

void __dt__3StrFv(void *STRING, s32 FLAGS);

#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);

#include "game/widget/layout_items.h"

// the destructor of the window with a title
void *TitleWindowDestroy(void *OBJECT, s16 FLAGS) {
  Window800E4638 *WINDOW = OBJECT;
  if (OBJECT != NULL) {
    WINDOW->BASE.BASE.BASE.VT = STATIC_VTABLE(lbl_80298098);
    __dt__3StrFv(&WINDOW->TITLE, -1);
    ChildWindowDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/widget/layout_items.h"

PORT_C_ENTRY void *TitleWindowDestroy(void *OBJECT, s16 FLAGS) {
  Window800E4638 *WINDOW = static_cast<Window800E4638 *>(OBJECT);
  if ((s16)FLAGS > 0) {
    delete WINDOW;
  } else if (WINDOW != NULL) {
    WINDOW->~Window800E4638();
  }
  return OBJECT;
}
#endif
