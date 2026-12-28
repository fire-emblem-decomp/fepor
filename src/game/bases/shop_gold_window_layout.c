#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/window_margins.h"

// the margins of the shops' window with price, gold and stock, V8 of its class
extern "C" void ShopGoldWindowLayout(V802A031C *WINDOW) {
  WINDOW->TEXT_X = 24;
  WINDOW->TEXT_Y = 0;
  set_margins(WINDOW, 2, 2);
}
