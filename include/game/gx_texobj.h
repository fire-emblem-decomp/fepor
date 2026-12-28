#ifndef GAME_GX_TEXOBJ_H
#define GAME_GX_TEXOBJ_H

// the opaque sdk texture object, for units that build with the game's own sdk declarations.
// a port build takes GXTexObj from aurora instead
#ifdef PORT_GAME_SDK
typedef struct GXTexObj {
  u32 dummy[8];
} GXTexObj;
#endif

#endif
