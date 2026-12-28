#include "game/byte_pointer_vtbl.h"
#include "game/widget/button_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"

void __dt__3StrFv(void *STRING, s32 FLAGS);

#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);

#include "game/widget/button_widget.h"

// the destructor of the button
void *ButtonDestroy(void *OBJECT, s16 FLAGS) {
  Widget800E90F4 *BUTTON = OBJECT;
  if (OBJECT != NULL) {
    BUTTON->BASE.BASE.BASE.VT = STATIC_VTABLE(lbl_80298200);
    __dt__3StrFv(&BUTTON->TEXT, -1);
    ChildWindowDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/widget/button_widget.h"

PORT_C_ENTRY void *ButtonDestroy(void *OBJECT, s16 FLAGS) {
  Widget800E90F4 *BUTTON = static_cast<Widget800E90F4 *>(OBJECT);
  if (FLAGS > 0) {
    delete BUTTON;
  } else if (BUTTON != NULL) {
    BUTTON->~Widget800E90F4();
  }
  return OBJECT;
}
#endif
