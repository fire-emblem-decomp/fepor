#include "m2c/m2c_prelude.h"

#include "game/menu/window_corners.h"

// the window this one hangs in
Rec8014071C *WindowParent(const Rec8014071C *WINDOW) {
  return WINDOW->PARENT;
}
