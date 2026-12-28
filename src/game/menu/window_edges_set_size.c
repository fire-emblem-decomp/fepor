#include "m2c/m2c_prelude.h"
#include "game/menu/window_corners.h"

// gives a window a size, its corner stays. for WindowSizeProcStart
void WindowEdgesSetSize(WindowEdges *WINDOW, Pt8014071C SIZE) {
  WINDOW->END.X = WINDOW->CORNER.X + SIZE.X;
  WINDOW->END.Y = WINDOW->CORNER.Y + SIZE.Y;
}
