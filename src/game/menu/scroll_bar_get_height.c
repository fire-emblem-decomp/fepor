#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

// the length of a scroll bar that stands
extern "C" s16 ScrollBarGetHeight(V8029C298 *WINDOW) {
  return (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
}
