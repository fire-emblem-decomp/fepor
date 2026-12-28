#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/gx_cache_state.h"

#ifdef PORT_GAME_SDK
void GXSetZMode(u8, s32, u8);
#endif

// the settings of the graphics chip that change often go through functions like this one, which leave the call out when nothing
// changes. this one says whether depth counts, which points are in front (GXCompare), and whether they cover later ones
void GXCacheZMode(u8 TEST, s32 COMPARE, u8 WRITE) {
  u32 KEY = TEST + (COMPARE << 8) + (WRITE << 16);
  if (KEY != lbl_803755B4) {
    GXSetZMode(TEST, COMPARE, WRITE);
    lbl_803755B4 = KEY;
  }
}
