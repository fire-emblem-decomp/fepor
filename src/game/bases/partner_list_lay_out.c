#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"

#include "game/menu/win_bounds.h"

// the content of the window with the partners is 3 and 5 pixels smaller than its frame on each side
void PartnerListLayOut(WinBounds *WINDOW) {
  s16 BOTTOM = (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 5;
  s16 RIGHT = (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 3;
  WINDOW->CLIENT_LEFT = 3;
  WINDOW->CLIENT_TOP = 5;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}
