#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"

#ifdef __MWERKS__
#include "game/widget/placed_widget.h"
void __dl__FPv(void *BLOCK);
#endif

// the destructor of the widget with a position
void *PlacedWidgetDestroy(void *OBJECT, s32 FLAGS) {
  if (OBJECT != NULL) {
#ifdef __MWERKS__
    Widget800E3540 *WIDGET = OBJECT;
    WIDGET->BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_80298040);
#endif
    WidgetDestroy(OBJECT, 0);
    if ((s16)FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
