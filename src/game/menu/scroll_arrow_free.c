#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

// the pictures of a scroll arrow
extern "C" void ScrollArrowFree(V8029F5E0 *ARROW) {
  ResFixHdr *PICTURES;

  PICTURES = ARROW->PICTURES;
  if (PICTURES != NULL) {
    TexturesRelease(PICTURES);
  }
}
