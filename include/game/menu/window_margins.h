// the client area of a window as the window less a margin at the sides and one at the top and the bottom
#ifndef GAME_WINDOW_MARGINS_H
#define GAME_WINDOW_MARGINS_H

#include "game/menu/ui_constructors.h"

static inline void set_client_area(V8029C298 *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  WINDOW->CLIENT_LEFT = LEFT;
  WINDOW->CLIENT_TOP = TOP;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}

static inline void set_margins(V8029C298 *WINDOW, s16 SIDE, s16 TOP) {
  set_client_area(WINDOW, SIDE, TOP, (s16)(WINDOW->RIGHT - WINDOW->LEFT) - SIDE, (s16)(WINDOW->BOTTOM - WINDOW->TOP) - TOP);
}

#endif
