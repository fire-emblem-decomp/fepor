#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/gx_cache_state.h"

#ifdef PORT_GAME_SDK
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
#endif

// which alpha a point needs to show at all, as two comparisons (GXCompare) and how they go together (GXAlphaOp)
void GXCacheAlphaCompare(s32 COMPARE_0, u8 VALUE_0, s32 TOGETHER, s32 COMPARE_1, u8 VALUE_1) {
  u32 KEY;
  KEY = COMPARE_0 + (VALUE_0 << 4) + (TOGETHER << 8) + (COMPARE_1 << 12) + (VALUE_1 << 16);
  if (lbl_803755B0 != KEY) {
    GXSetAlphaCompare(COMPARE_0, VALUE_0, TOGETHER, COMPARE_1, VALUE_1);
    lbl_803755B0 = KEY;
  }
}
