// a point in a window's client area as a Pos__10. the host window computes it, the DOL calls WindowToScreen. needs c++ mode,
// so include it after #pragma cplusplus on
#ifndef GAME_WINDOW_CLIENT_POSITION_H
#define GAME_WINDOW_CLIENT_POSITION_H
#include "game/menu/ui_constructors.h"
#include "game/pos_10.h"
#include "game/menu/window_record_view.h"

static inline Pos__10 window_client_position(const V8029C298 *WINDOW, s16 X, s16 Y) {
#ifdef __MWERKS__
  Pt8014071C POSITION;
  Pt8014071C OUT;
  POSITION.X = X;
  POSITION.Y = Y;
  return Pos__10(*WindowToScreen(window_record(WINDOW), &OUT, &POSITION));
#else
  const CtorSize POSITION = WINDOW->client_position(CtorSize{X, Y});
  return Pos__10(POSITION.x, POSITION.y);
#endif
}

// the same point written through OUT, for callers that copy the result into a caller-owned point
static inline void window_client_position_out(Pos__10 *RESULT, const V8029C298 *WINDOW, s16 X, s16 Y) {
#ifdef __MWERKS__
  Pt8014071C POSITION;
  Pt8014071C OUT;
  POSITION.X = X;
  POSITION.Y = Y;
  *RESULT = *WindowToScreen(window_record(WINDOW), &OUT, &POSITION);
#else
  const CtorSize POSITION = WINDOW->client_position(CtorSize{X, Y});
  RESULT->x = POSITION.x;
  RESULT->y = POSITION.y;
#endif
}

// the point at POINT moved to the window's client position in place
static inline void window_client_point(const V8029C298 *WINDOW, Pt8014071C *POINT) {
#ifdef __MWERKS__
  WindowToScreen(window_record(WINDOW), POINT, POINT);
#else
  const CtorSize POSITION = WINDOW->client_position(CtorSize{POINT->X, POINT->Y});
  POINT->X = POSITION.x;
  POINT->Y = POSITION.y;
#endif
}
#endif
