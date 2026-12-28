#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/rect16.h"

// whether two rectangles touch
s32 RectsTouch(Rect16 *FIRST, Rect16 *SECOND) {
  if (FIRST->x1 < SECOND->x0) {
    return 0;
  }
  if (SECOND->x1 < FIRST->x0) {
    return 0;
  }
  if (FIRST->y1 < SECOND->y0) {
    return 0;
  }
  return SECOND->y1 >= FIRST->y0;
}
