#include "m2c/m2c_prelude.h"

#include "game/menu/win_bounds.h"

// the content of this window starts 3 to the right and 5 down
void UnitStatsLayOut(WinBounds *WINDOW) {
  s16 BOTTOM = (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 5;
  s16 RIGHT = (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 3;
  WINDOW->CLIENT_LEFT = 3;
  WINDOW->CLIENT_TOP = 5;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}
