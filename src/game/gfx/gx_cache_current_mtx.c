#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/gx_cache_state.h"

#ifdef PORT_GAME_SDK
void GXSetCurrentMtx(u32);
#endif

// which of the loaded matrices counts
void GXCacheCurrentMtx(u32 MATRIX) {
  if (lbl_803755A8 != MATRIX) {
    GXSetCurrentMtx(MATRIX);
    lbl_803755A8 = MATRIX;
  }
}
