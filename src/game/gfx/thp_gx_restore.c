#include "m2c/m2c_prelude.h"
#include <dolphin/gx/GXEnum.h>
#include "game/proto/gfx_functions.h"
#include "game/proto/gx_cache.h"

#ifdef PORT_GAME_SDK
void GXSetTevSwapModeTable(s32 TABLE, s32 R, s32 G, s32 B, s32 A);
#endif

// THPGXRestore of the sdk, plain drawing again after a movie picture
void THPGXRestore(void) {
  GXCacheZMode(1, GX_ALWAYS, 0);
  GXCacheBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
  GXCacheNumTexGens(1);
  GXCacheNumChans(0);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXCacheTevOp(GX_TEVSTAGE0, GX_REPLACE);
  GXCacheTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXCacheTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXCacheTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXCacheTevSwapMode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
  GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
  GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
  GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
}
