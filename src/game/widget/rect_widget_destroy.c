#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"

#ifdef __MWERKS__
#include "game/widget/rect_widget.h"
void __dl__FPv(void *BLOCK);
#endif

// the destructor of the rectangle widget
void *RectWidgetDestroy(void *OBJECT, s16 FLAGS) {
  if (OBJECT != NULL) {
#ifdef __MWERKS__
    Widget800E30D0 *WIDGET = OBJECT;
    WIDGET->BASE.BASE.VT = VTABLE_ADDRESS_8028EBE0(lbl_80298008);
#endif
    if (OBJECT != NULL) {
#ifdef __MWERKS__
      WIDGET->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_80298040);
#endif
      WidgetDestroy(OBJECT, 0);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
