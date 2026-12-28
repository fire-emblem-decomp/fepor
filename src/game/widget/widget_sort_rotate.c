#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"

// rotate: swaps two runs in place
void WidgetSortRotate(s32 *FIRST, s32 *MIDDLE, s32 *LAST, s32 TAG) {
  s32 HELD;
  s32 *NEXT = MIDDLE;
  while (1) {
    HELD = *FIRST;
    *FIRST = *NEXT;
    *NEXT = HELD;
    FIRST++;
    if (FIRST == MIDDLE) {
      NEXT++;
      if (NEXT == LAST) {
        return;
      }
      MIDDLE = NEXT;
    } else {
      NEXT++;
      if (NEXT == LAST) {
        NEXT = MIDDLE;
      }
    }
  }
}
