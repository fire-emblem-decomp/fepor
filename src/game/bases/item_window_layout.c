#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/window_margins.h"

// makes the window of the picked item as high as its line and the margins, V8 of its class
extern "C" void ItemWindowLayout(V802A0384 *WINDOW) {
  WINDOW->BOTTOM = WINDOW->TOP + (s16)(WINDOW->LINE_HEIGHT + (WINDOW->MARGIN_Y * 2 + 16));
  set_margins(WINDOW, 2, 8);
}
