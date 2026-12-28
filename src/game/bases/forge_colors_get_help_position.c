#include "m2c/m2c_prelude.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/menu/window_corners.h"
typedef struct TextSizePair801B07B0 {
  Pt8014071C POSITION;
} ScreenPoint;
#pragma cplusplus on
#include "game/bases/forge_color_window.h"

// where the help for the row of the hand opens, on the screen
extern "C" void ForgeColorsGetHelpPosition(ScreenPoint *RESULT, const V802A16C4 *WINDOW) {
#ifdef __MWERKS__
  Pt8014071C ON_SCREEN;
#endif
  Pt8014071C POINT;
  s16 X;
  s16 Y;

  switch (WINDOW->ROW) {
  case FORGE_COLOR_PALETTE:
    X = WINDOW->COLOR * 26 + 40;
    Y = 24;
    break;
  case FORGE_COLOR_NONE:
    X = 36;
    Y = 80;
    break;
  case FORGE_COLOR_END:
    X = 144;
    Y = 80;
    break;
  }
  POINT.X = X;
  POINT.Y = Y;
#ifdef __MWERKS__
  RESULT->POSITION = *WindowToScreen(reinterpret_cast<const Rec8014071C *>(WINDOW), &ON_SCREEN, &POINT);
#else
  const CtorSize PLACE = WINDOW->client_position(CtorSize{POINT.X, POINT.Y});
  RESULT->POSITION.X = PLACE.x;
  RESULT->POSITION.Y = PLACE.y;
#endif
}

#ifndef __MWERKS__
CtorSize V802A16C4::help_position() const {
  ScreenPoint POINT;
  ForgeColorsGetHelpPosition(&POINT, this);
  return CtorSize{POINT.POSITION.X, POINT.POSITION.Y};
}
#endif
