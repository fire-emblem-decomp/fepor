#include "m2c/m2c_prelude.h"
#include "game/menu/window_corners.h"

// the size of a window, for WindowSizeProcStart
void WindowEdgesGetSize(Pt8014071C *SIZE, WindowEdges WINDOW) {
  s16 LEFT = WINDOW.CORNER.X, RIGHT = WINDOW.END.X, TOP = WINDOW.CORNER.Y, BOTTOM = WINDOW.END.Y;
  SIZE->X = RIGHT - LEFT;
  SIZE->Y = BOTTOM - TOP;
}
