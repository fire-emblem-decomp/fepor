#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/gx_cache_state.h"

// a stitched mesh has changed the matrix behind the back of GXCacheCurrentMtx
void GXCacheForgetMatrix(void) {
  lbl_803755A8 = -1;
}
