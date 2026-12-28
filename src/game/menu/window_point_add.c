#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions_apart.h"

#include "game/menu/window_corners.h"

// adds a point to this one
Pt8014071C *WindowPointAdd(Pt8014071C *POINT, Pt8014071C OTHER) {
  POINT->X += OTHER.X;
  POINT->Y += OTHER.Y;
  return POINT;
}
