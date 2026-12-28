#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/widget_record.h"

// the place of a widget's layer among the layers, by which the widgets are sorted for the draw
s32 WidgetGetLayerIndex(void *OBJECT) {
  return ((const Widget800DFFEC *)OBJECT)->LAYER;
}
