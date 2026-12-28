#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/widget/desktop_widget.h"

// draws a widget (slot 5): only when it and its layer are shown
extern "C" {
#ifdef __MWERKS__
void WidgetDrawIfShown(Widget800DFFEC *WIDGET, s32 CONTEXT) {
  if (WIDGET->F3C != 0 && WIDGET->LAYERRES != NULL && ((Widget800DFFEC *)WIDGET->LAYERRES)->SHOW != 0 && WIDGET->SHOW != 0) {
    ((Win800E4ED4Input *)WIDGET)->v3(CONTEXT);
  }
}
#else
void WidgetDrawIfShown(void *OBJECT, void *CONTEXT) {
  static_cast<Widget800DFFEC *>(OBJECT)->v5(CONTEXT);
}
#endif
}
