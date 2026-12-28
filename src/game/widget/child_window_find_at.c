#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/widget_functions_apart.h"
#include "game/widget/desktop_widget.h"
#ifdef __MWERKS__
#include "game/widget/widget_list.h"

static inline s32 count(List800E0A14 *LIST) { return LIST ? LIST->COUNT : 0; }
static inline Win800E4ED4Input *at(List800E0A14 *LIST, s32 i) { return i < count(LIST) ? (Win800E4ED4Input *)LIST->v4(i) : 0; }
extern "C" {

// the window under the pointer, a child before its parent and the last one before the others. tells the windows on the
// way whether the pointer is over them
Win800E4ED4 *ChildWindowFindAt(Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  s32 i;
  if (!WidgetIsShown(WINDOW)) return 0;
  if (X > WINDOW->BASE.X && X < WINDOW->BASE.X + WINDOW->W && Y > WINDOW->BASE.Y && Y < WINDOW->BASE.Y + WINDOW->H) {
    if (WINDOW->CHILDREN) {
      for (i = count(WINDOW->CHILDREN) - 1; i >= 0; i--) {
        Win800E4ED4 *HIT = at(WINDOW->CHILDREN, i)->v17(X, Y);
        if (HIT) return HIT;
      }
    }
    WINDOW->OVER = 1;
    ((Win800E4ED4Input *)WINDOW)->v15(X, Y);
    return WINDOW;
  }
  WINDOW->PRESSED = 0;
  WINDOW->RELEASED = 0;
  WINDOW->OVER = 0;
  ((Win800E4ED4Input *)WINDOW)->v16(X, Y);
  return 0;
}
}

#else

PORT_C_ENTRY Win800E4ED4 *ChildWindowFindAt(Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  return WINDOW->Win800E4ED4::v17(X, Y);
}
#endif
