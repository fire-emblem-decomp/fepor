#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/widget/desktop_widget.h"

// the button goes up over the window
extern "C" void ChildWindowEndPress(Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  if (WINDOW->PRESSED) {
    WINDOW->PRESSED = 0;
    WINDOW->RELEASED = 1;
  }
#ifdef __MWERKS__
  ((Win800E4ED4Input *)WINDOW)->v14(X, Y);
#else
  WINDOW->v14(X, Y);
#endif
  if (WINDOW->ON_CLICK != NULL) WINDOW->ON_CLICK(WINDOW, X, Y);
}
