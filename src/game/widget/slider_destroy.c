#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"

#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);

#include "game/widget/layout_items.h"
// the destructor of the slider
void *SliderDestroy(void *OBJECT, s32 FLAGS) {
  if (OBJECT != NULL) {
    ((Slider800EE8FC *)OBJECT)->BASE.BASE.BASE.VT = STATIC_VTABLE(lbl_802984A8);
    ChildWindowDestroy(OBJECT, 0);
    if ((s16)FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/widget/layout_items.h"

PORT_C_ENTRY void *SliderDestroy(void *OBJECT, s32 FLAGS) {
  Slider800EE8FC *WINDOW = static_cast<Slider800EE8FC *>(OBJECT);
  if ((s16)FLAGS > 0) {
    delete WINDOW;
  } else if (WINDOW != NULL) {
    WINDOW->~Slider800EE8FC();
  }
  return OBJECT;
}
#endif
