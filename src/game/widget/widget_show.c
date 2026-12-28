#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/widget_record.h"

// shows a widget
void WidgetShow(void *OBJECT) {
  ((Widget800DFFEC *)OBJECT)->SHOW = 1;
}
