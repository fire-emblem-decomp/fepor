#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/widget_record.h"

// hides a widget
void WidgetHide(void *OBJECT) {
  ((Widget800DFFEC *)OBJECT)->SHOW = 0;
}
