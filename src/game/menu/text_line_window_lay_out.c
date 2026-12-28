#include "m2c/m2c_prelude.h"
#include "game/menu/win_bounds.h"

// the content of this window reaches to its edges
void TextLineWindowLayOut(WinBounds *WINDOW) {
  s16 HEIGHT = WINDOW->BOTTOM - WINDOW->TOP;
  s16 WIDTH = WINDOW->RIGHT - WINDOW->LEFT;
  WINDOW->CLIENT_LEFT = 0;
  WINDOW->CLIENT_TOP = 0;
  WINDOW->CLIENT_RIGHT = WIDTH;
  WINDOW->CLIENT_BOTTOM = HEIGHT;
}
