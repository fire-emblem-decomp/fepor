#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/map/map_pool.h"

extern "C" void ScrollArrowLoad(V8029F5E0 *ARROW) {
  ARROW->PICTURES = TexturesLoad(lbl_80282270);
}
