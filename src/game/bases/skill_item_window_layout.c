#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/window_margins.h"

// the margins of the window with the item of a skill, V8 of its class
extern "C" void SkillItemWindowLayout(V802A02BC *WINDOW) {
  WINDOW->TEXT_X = 24;
  WINDOW->TEXT_Y = 0;
  set_margins(WINDOW, 2, 2);
}
