#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/bases/info_list_window.h"
#include "game/menu/window_margins.h"
#include "game/menu/window_scrollbar.h"

#ifdef __MWERKS__
extern "C" {
void WindowRemoveChild(void *WINDOW, void *CHILD);
void WindowAddChild(void *WINDOW, void *CHILD);
void *__nw__FUl(s32 SIZE);
V8029B91C *ListScrollBarConstruct(V8029B91C *BAR, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
}
#endif

static inline s16 client_width(const V8029C298 *WINDOW) { return WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT; }
static inline s16 client_height(const V8029C298 *WINDOW) { return WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP; }

// lays the list of the base conversations out: the arrows at the middle of the upper and the lower edge, and a new scroll bar at the
// right
extern "C" void InfoListLayOut(Ctor801C41B4 *WINDOW) {
  set_margins(WINDOW, 2, 8);
  WINDOW->UP_ARROW.set_position(client_width(WINDOW) >> 1, 0, 0);
  WINDOW->DOWN_ARROW.set_position(client_width(WINDOW) >> 1, client_height(WINDOW), 0);
#ifdef __MWERKS__
  V8029B91C *BAR;
  void *OLD;

  OLD = WINDOW->SCROLLBAR;
  if (OLD != NULL) {
    WindowRemoveChild(WINDOW, OLD);
  }
  BAR = (V8029B91C *)__nw__FUl(sizeof(V8029B91C));
  if (BAR != 0) {
    BAR = ListScrollBarConstruct(BAR, client_width(WINDOW) - 0x10, 0, 9, client_height(WINDOW) - 0x10, WINDOW->DEPTH - 5);
  }
  WINDOW->SCROLLBAR = BAR;
  WINDOW->SCROLLBAR->STYLE = 2;
  WindowAddChild(WINDOW, WINDOW->SCROLLBAR);
#else
  WINDOW->SCROLLBAR = replace_window_scrollbar(*WINDOW, WINDOW->SCROLLBAR, client_width(WINDOW) - 0x10, client_height(WINDOW) - 0x10, 2);
#endif
}
