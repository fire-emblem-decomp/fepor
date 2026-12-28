#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/window_margins.h"

// the margins of the convoy window, V8 of its class
extern "C" void ConvoyWindowLayout(V802A0278 *WINDOW) {
  WINDOW->TEXT_X = 8;
  WINDOW->TEXT_Y = 0;
  set_margins(WINDOW, 28, 20);
}
