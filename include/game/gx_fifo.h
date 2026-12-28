// the sdk's inline vertex writes into the write-gather pipe for mwcc, the host gets them from aurora
#ifndef GAME_GX_FIFO_H
#define GAME_GX_FIFO_H

#ifdef PORT_GAME_SDK
#include "game/ppcwgpipe.h"
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
  GXWGFifo.f32 = x;
  GXWGFifo.f32 = y;
  GXWGFifo.f32 = z;
}

static inline void GXPosition3s16(const s16 x, const s16 y, const s16 z) {
  GXWGFifo.s16 = x;
  GXWGFifo.s16 = y;
  GXWGFifo.s16 = z;
}

// a unit whose original had the bytes without const defines this before the include
#ifdef GX_COLOR_BYTES_PLAIN
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
#else
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
#endif
  GXWGFifo.u8 = r;
  GXWGFifo.u8 = g;
  GXWGFifo.u8 = b;
  GXWGFifo.u8 = a;
}

static inline void GXTexCoord2f32(const f32 s, const f32 t) {
  GXWGFifo.f32 = s;
  GXWGFifo.f32 = t;
}

static inline void GXTexCoord2s16(const s16 s, const s16 t) {
  GXWGFifo.s16 = s;
  GXWGFifo.s16 = t;
}

static inline void GXTexCoord2u16(const u16 s, const u16 t) {
  GXWGFifo.u16 = s;
  GXWGFifo.u16 = t;
}

static inline void GXTexCoord2u8(const u8 s, const u8 t) {
  GXWGFifo.u8 = s;
  GXWGFifo.u8 = t;
}
#else
#include <dolphin/gx/GXVert.h>
#endif

#endif
