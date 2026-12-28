#include "m2c/m2c_prelude.h"
#include "game/gfx/display_modes.h"
#include "game/proto/gfx_functions.h"

// the better picture mode of the television: progressive, or with 60 hz
void *DisplayGetBetterMode(void) {
  return DISPLAY_BETTER_MODE;
}
