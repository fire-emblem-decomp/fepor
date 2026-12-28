#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/widget_functions.h"
#include "game/widget/widget_order.h"
#pragma use_lmw_stmw on

static inline s32 is_below(void *LEFT, void *RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

// insertion sort, for up to 20 widgets
void WidgetSortInsertion(void **FIRST, void **LAST, struct Cmp COMPARE) {
  void **I;
  void *WIDGET;
  void **BEFORE;
  void **HOLE;

  if (FIRST == LAST) {
    return;
  }
  for (I = FIRST + 1; I < LAST; I++) {
    WIDGET = *I;
    BEFORE = I;
    HOLE = I;
    for (; FIRST < HOLE && is_below(WIDGET, *--BEFORE); HOLE--) {
      *HOLE = *BEFORE;
    }
    *HOLE = WIDGET;
  }
}
