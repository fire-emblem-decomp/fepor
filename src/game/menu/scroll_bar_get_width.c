#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

// the length of a scroll bar that lies
extern "C" s16 ScrollBarGetWidth(V8029C298 *WINDOW) {
  return (s16)(WINDOW->RIGHT - WINDOW->LEFT);
}
