#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/gx_cache_state.h"

#ifdef PORT_GAME_SDK
void GXSetZCompLoc(u8 before_tex);
#endif

// whether depth is tested before the texture is read. it has to be behind it where the alpha of the texture decides what shows
void GXCacheZCompLoc(u8 BEFORE_TEXTURE) {
  if (lbl_803755AC != BEFORE_TEXTURE) {
    GXSetZCompLoc(BEFORE_TEXTURE);
    lbl_803755AC = BEFORE_TEXTURE;
  }
}
