#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/forge_preview_window.h"
#include "game/menu/window_margins.h"

// the margins of the window with the model of a weapon, V8 of its class
extern "C" void ForgePreviewLayout(V802A0350 *WINDOW) {
  WINDOW->MARGIN_X = 0;
  WINDOW->MARGIN_Y = 0;
  set_margins(WINDOW, 2, 8);
}
