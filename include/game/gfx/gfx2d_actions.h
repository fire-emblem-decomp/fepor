#ifndef GAME_GFX2D_ACTIONS_H
#define GAME_GFX2D_ACTIONS_H

#ifndef __MWERKS__
#include "game/gfx/gfx2d_queue.h"
#include <stdint.h>

PORT_C_BEGIN
void port_gfx2d_801408F4(void *ARGUMENT);
void port_gfx2d_8007CF30(void *ARGUMENT);
void port_gfx2d_801B0358(void *ARGUMENT);
void port_gfx2d_801F8C4C(void *ARGUMENT);
void port_gfx2d_801316F0(void *ARGUMENT);
void port_gfx2d_80131690(void *ARGUMENT);
void port_gfx2d_801316C0(void *ARGUMENT);
void port_gfx2d_80131630(void *ARGUMENT);
void port_gfx2d_80131090(void *ARGUMENT);
void port_gfx2d_80069E24(void *ARGUMENT);
void port_gfx2d_80131660(void *ARGUMENT);
void port_gfx2d_8005449C(void *ARGUMENT);
void port_gfx2d_8004E034(void *ARGUMENT);
void port_gfx2d_801C73B0(void *ARGUMENT);
void port_gfx2d_80192564(void *ARGUMENT);
void port_gfx2d_801CBEC8(void *ARGUMENT);
void port_gfx2d_801235C4(void *ARGUMENT);
void port_gfx2d_80206EF4(void *ARGUMENT);
void port_gfx2d_8016A25C(void *ARGUMENT);
void port_gfx2d_801FD518(void *ARGUMENT);
void port_gfx2d_801B88F8(void *ARGUMENT);
void port_gfx2d_8013BFCC(void *ARGUMENT);
void port_gfx2d_8008662C(void *ARGUMENT);
void port_gfx2d_800865BC(void *ARGUMENT);
void port_gfx2d_801D5EC0(void *ARGUMENT);
void port_gfx2d_801D34A4(void *ARGUMENT);
void port_gfx2d_801E8AC8(void *ARGUMENT);
void port_gfx2d_80139780(void *ARGUMENT);
void port_gfx2d_80126424(void *ARGUMENT);
void port_gfx2d_8008D020(void *ARGUMENT);
void port_gfx2d_80122880(void *ARGUMENT);
PORT_C_END

// queues a clip rectangle. the queue is drawn in the next frame, when the window that owns the rectangle may be gone, so a
// 64 bit host passes the four halfwords in the argument itself
typedef union PortClipArgument {
  s16 V[4];
  void *P;
} PortClipArgument;
static inline void port_gfx2d_clip(const void *RECT) {
#if UINTPTR_MAX > 0xFFFFFFFFu
  const s16 *FROM = (const s16 *)RECT;
  PortClipArgument ARG;
  s32 i;
  for (i = 0; i < 4; i++) ARG.V[i] = FROM[i];
  port_gfx2d_state_action(port_gfx2d_801408F4, ARG.P);
#else
  port_gfx2d_state_action(port_gfx2d_801408F4, (void *)RECT);
#endif
}
#endif

#endif
