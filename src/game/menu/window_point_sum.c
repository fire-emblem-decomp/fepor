#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions_apart.h"

#include "game/menu/window_corners.h"

// the sum of two points
void WindowPointSum(Pt8014071C *SUM, Pt8014071C *LEFT, Pt8014071C *RIGHT) {
  Pt8014071C POINT = *LEFT;

  POINT.X += RIGHT->X;
  POINT.Y += RIGHT->Y;
  *SUM = POINT;
}
