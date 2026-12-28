#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/widget/desktop_widget.h"

// the button goes down over the window. remembers where, for a drag
extern "C" void ChildWindowBeginPress(Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  WINDOW->PRESSED = 1;
  WINDOW->RELEASED = 0;
  WINDOW->PRESS_X = X;
  WINDOW->PRESS_Y = Y;
  WINDOW->PRESS_LEFT = WINDOW->HOMEX;
  WINDOW->PRESS_SCROLL_Y = WINDOW->HOMEY;
#ifdef __MWERKS__
  ((Win800E4ED4Input *)WINDOW)->v12(X, Y);
#else
  WINDOW->v12(X, Y);
#endif
}
