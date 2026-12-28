#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#pragma use_lmw_stmw on

static inline s32 is_below(void *LEFT, void *RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

// upper_bound: the first place behind everything that is not above VALUE
void **WidgetSortUpperBound(void **FIRST, void **LAST, void **VALUE) {
  s32 COUNT;
  void **MID;
  s32 HALF;

  COUNT = LAST - FIRST;
  while (COUNT > 0) {
    HALF = COUNT / 2;
    MID = FIRST + HALF;
    if (!is_below(*VALUE, *MID)) {
      FIRST = MID + 1;
      COUNT -= HALF + 1;
    } else {
      COUNT = HALF;
    }
  }
  return FIRST;
}
