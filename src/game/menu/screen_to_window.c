#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions_apart.h"

static inline Pt8014071C subtract(Pt8014071C POINT, const Pt8014071C *OTHER) {
  POINT.X -= OTHER->X;
  POINT.Y -= OTHER->Y;
  return POINT;
}

// a point of the screen as seen from the client area of a window, the way back from WindowToScreen
Pt8014071C *ScreenToWindow(void *WINDOW, Pt8014071C *OUT, Pt8014071C *IN) {
  Pt8014071C CORNER;
  Pt8014071C POINT;

  CORNER.X = 0;
  CORNER.Y = 0;
  WindowToScreen(WINDOW, &CORNER, &CORNER);
  POINT = subtract(*IN, &CORNER);
  OUT->X = POINT.X;
  OUT->Y = POINT.Y;
  return OUT;
}
