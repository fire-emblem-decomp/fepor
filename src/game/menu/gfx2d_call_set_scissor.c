#include "m2c/m2c_prelude.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/port_wide.h"
#include "game/rect_xywh.h"
#include "game/proto/menu_functions.h"

#ifdef PORT_GAME_SDK
void GXSetScissor(u32 X, u32 Y, u32 WIDTH, u32 HEIGHT);
#endif

// what the 2d queue calls to cut off what follows, for level_up.c
void Gfx2DCallSetScissor(void *UNUSED, RectXYWH16 *CLIP) {
  PORT_SCISSOR_2D(CLIP->x, CLIP->y, CLIP->w, CLIP->h);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801B88F8(void *ARGUMENT) {
  Gfx2DCallSetScissor(NULL, (RectXYWH16 *)ARGUMENT);
}
#endif
