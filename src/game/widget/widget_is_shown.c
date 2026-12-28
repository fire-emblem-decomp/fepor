#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/widget/widget_record.h"

u8 WidgetIsShown(void *OBJECT) {
  return ((const Widget800DFFEC *)OBJECT)->SHOW;
}
