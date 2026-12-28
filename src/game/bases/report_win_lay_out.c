#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_report_window.h"

#define MARGIN_X 4
#define MARGIN_Y 8

static inline s16 window_width(const V8029C298 *WINDOW) { return WINDOW->RIGHT - WINDOW->LEFT; }
static inline s16 window_height(const V8029C298 *WINDOW) { return WINDOW->BOTTOM - WINDOW->TOP; }

static inline void set_client_area(V8029C298 *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  WINDOW->CLIENT_LEFT = LEFT;
  WINDOW->CLIENT_TOP = TOP;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}

// lays the report out, with the arrows in the middle of its edges. V8 of its class
extern "C" void ReportWinLayOut(Ctor801D6884 *WINDOW) {
  set_client_area(WINDOW, MARGIN_X, MARGIN_Y, window_width(WINDOW) - MARGIN_X, window_height(WINDOW) - MARGIN_Y);
  WINDOW->UP_ARROW.set_position(WINDOW->width() >> 1, 0, 0);
  WINDOW->DOWN_ARROW.set_position(WINDOW->width() >> 1, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP, 0);
}

#ifndef __MWERKS__
void Ctor801D6884::V8() { ReportWinLayOut(this); }
#endif
