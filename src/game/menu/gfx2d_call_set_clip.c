#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/gfx/gfx2d_actions.h"
#if !defined(__MWERKS__) && defined(PORT_GAME_SDK)
PORT_C_ENTRY void *memcpy(void *OUT, const void *IN, PORT_SIZE_T SIZE);
#endif
#include "game/proto/menu_functions_apart.h"
#ifdef PORT_GAME_SDK
void GXSetScissor(u32 LEFT, u32 TOP, u32 WIDTH, u32 HEIGHT);
#endif

#include "game/rect16.h"

static inline s16 on_screen(s16 EDGE) {
  return EDGE < 0 ? 0 : (EDGE > 0x7FF ? 0x7FF : EDGE);
}

// sets the clip rectangle of what the 2d queue draws from here on, handed to Gfx2DStateSetCall
void Gfx2DCallSetClip(void *UNUSED, Rect16 *CLIP) {
  Rect16 RECT = *CLIP;
  RECT.x0 = on_screen(RECT.x0);
  RECT.y0 = on_screen(RECT.y0);
  RECT.x1 = on_screen(RECT.x1);
  RECT.y1 = on_screen(RECT.y1);
  PORT_SCISSOR_2D(RECT.x0, RECT.y0, (s16)(RECT.x1 - RECT.x0), (s16)(RECT.y1 - RECT.y0));
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801408F4(void *ARGUMENT) {
  // see port_gfx2d_clip
  Rect16 RECT;
#if UINTPTR_MAX > 0xFFFFFFFFu
  memcpy(&RECT, &ARGUMENT, sizeof(RECT));
#else
  memcpy(&RECT, ARGUMENT, sizeof(RECT));
#endif
  Gfx2DCallSetClip(NULL, &RECT);
}
#endif
