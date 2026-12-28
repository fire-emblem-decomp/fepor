#ifndef GAME_GX_CACHE_STATE_H
#define GAME_GX_CACHE_STATE_H

// shadow copies of the last GX state sent, so repeated calls skip the GX call. all four are
// reset to -1 by the init function in gx_cache.c. each holds the arguments packed into a key
extern u32 lbl_803755A8;  // current matrix (GXCacheCurrentMtx)
extern u32 lbl_803755AC;  // z compare location (GXCacheZCompLoc)
extern u32 lbl_803755B0;  // alpha compare (GXCacheAlphaCompare)
extern u32 lbl_803755B4;  // z mode (GXCacheZMode)

#endif
