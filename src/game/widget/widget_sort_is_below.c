#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/widget_functions.h"

// the order of the sort: whether LEFT is on a lower layer. the functions from here to WidgetSortSwap are the parts of a
// std::stable_sort over the widgets
s32 WidgetSortIsBelow(void *COMPARE, sptr LEFT, sptr RIGHT) {
  s32 LEFT_LAYER = WidgetGetLayerIndex((void *)LEFT);
  s32 RIGHT_LAYER = WidgetGetLayerIndex((void *)RIGHT);
  return LEFT_LAYER < RIGHT_LAYER;
}
