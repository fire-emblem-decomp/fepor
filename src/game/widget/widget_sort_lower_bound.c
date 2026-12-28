#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"

typedef struct {
  void *p;
} Key;

#pragma use_lmw_stmw on
// lower_bound: the first place that is not below VALUE
void **WidgetSortLowerBound(void **FIRST, void **LAST, Key VALUE) {
  s32 LAYER;
  void *WIDGET;
  s32 COUNT;
  void **MIDDLE;
  s32 HALF;

  COUNT = LAST - FIRST;
  WIDGET = VALUE.p;
  while (COUNT > 0) {
    HALF = COUNT / 2;
    MIDDLE = FIRST + HALF;
    LAYER = WidgetGetLayerIndex(*MIDDLE);
    if (WidgetGetLayerIndex(WIDGET) > LAYER) {
      FIRST = MIDDLE + 1;
      COUNT -= HALF + 1;
    } else {
      COUNT = HALF;
    }
  }
  return FIRST;
}
