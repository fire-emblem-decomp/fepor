#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/menu/win_bounds.h"

// the inner part of the window with the skills of a unit
void BaseSkillListLayOut(WinBounds *WINDOW) {
  s16 BOTTOM = (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 5;
  s16 RIGHT = (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 3;
  WINDOW->CLIENT_LEFT = 3;
  WINDOW->CLIENT_TOP = 5;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}
