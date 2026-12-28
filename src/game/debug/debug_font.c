#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_batch.h"
#include "game/proto/debug_font.h"
#include "game/proto/gx_cache.h"
#include "game/gfx/gfx2d_queue.h"
#pragma force_active off

/* tu file DebugFontDraw */
#pragma push
// glyph takes the pen x by const reference, so the argument is evaluated once per quad
#pragma cplusplus on
#pragma force_active off
#ifndef PORT_AURORA
#include "game/ppcwgpipe.h"
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#endif
#ifdef PORT_GAME_SDK
#include "game/gx_texobj.h"
#endif
#include "game/mtx.h"
#include "game/gxcolor.h"
extern "C" {
#ifdef PORT_GAME_SDK
void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
void GXInitTexObjLOD(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32);
void GXLoadTexObj(GXTexObj *obj, s32 id);
void PSMTXScale(Mtx M, f32 X, f32 Y, f32 Z);
void GXLoadTexMtxImm(Mtx M, u32 ID, s32 TYPE);

void GXBegin(u8, u8, u16);
#endif
extern u8 lbl_8029CFE0[];
}

static inline void put_position(f32 X, f32 Y, f32 Z) {
#ifdef PORT_AURORA
  GXPosition3f32(X, Y, Z);
#else
  GXWGFifo.f32 = X;
  GXWGFifo.f32 = Y;
  GXWGFifo.f32 = Z;
#endif
}

static inline void put_color(u8 R, u8 G, u8 B, u8 A) {
#ifdef PORT_AURORA
  GXColor4u8(R, G, B, A);
#else
  GXWGFifo.u8 = R;
  GXWGFifo.u8 = G;
  GXWGFifo.u8 = B;
  GXWGFifo.u8 = A;
#endif
}

static inline void put_corner(f32 X, f32 Y, f32 Z, u8 R, u8 G, u8 B, const GXColor *COLOR, s32 S, s32 T) {
  put_position(X, Y, Z);
  put_color(R, G, B, COLOR->a);
  GXTexCoord2f32(S, T);
}

static inline void glyph(const f32 &X, f32 Y, f32 Z, u8 R, u8 G, u8 B, const GXColor *COLOR, s32 S, s32 T) {
  put_corner(X, Y, Z, R, G, B, COLOR, S, T);
  put_corner(X + 8.0f, Y, Z, R, G, B, COLOR, S + 8, T);
  put_corner(X + 8.0f, Y + 8.0f, Z, R, G, B, COLOR, S + 8, T + 8);
  put_corner(X, Y + 8.0f, Z, R, G, B, COLOR, S, T + 8);
}

#pragma force_active on
// draws a line of text in the debug font, 8 by 8 pixels a letter
extern "C" void DebugFontDraw(const GXColor COLOR, char *TEXT, f32 X, f32 Y, f32 Z) {
  GXTexObj FONT;
  Mtx SCALE;

  GXInitTexObj(&FONT, lbl_8029CFE0, 0x80, 0x20, PORT_SDK_ENUM(GXTexFmt, 0), PORT_SDK_ENUM(GXTexWrapMode, 0), PORT_SDK_ENUM(GXTexWrapMode, 0), 0);
  GXInitTexObjLOD(&FONT, PORT_SDK_ENUM(GXTexFilter, 0), PORT_SDK_ENUM(GXTexFilter, 0), 0.0f, 0.0f, 0.0f, 0, 0, PORT_SDK_ENUM(GXAnisotropy, 0));
  GXLoadTexObj(&FONT, PORT_SDK_ENUM(GXTexMapID, 0));
  PSMTXScale(SCALE, 0.0078125f, 0.03125f, 1.0f);
  GXLoadTexMtxImm(SCALE, 0x1E, PORT_SDK_ENUM(GXTexMtxType, 1));
  GXCacheTexCoordGen(0, 1, 4, 0x1E);
  GXCacheNumTexGens(1);
  GXCacheTevOp(0, 0);
  GXCacheTevOrder(0, 0, 0, 4);
  for (; *TEXT != 0; TEXT++, X += 8.0f) {
    if (*TEXT > 0x20 && *TEXT < 0x80) {
      s32 INDEX = *TEXT - 0x20;
      s32 COLUMN = INDEX & 0xF;
      s32 T = INDEX / 16;
      T *= 8;
      // there are only capitals, small letters use them too
      if (T >= 0x20) {
        T -= 0x10;
      }
      GXCacheBlendMode(1, 4, 5, 0);
      GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 0x14);
      s32 S = COLUMN * 8;
      // black at all four sides first, which is the outline
      glyph(X - 1.0f, Y, Z, 0, 0, 0, &COLOR, S, T);
      glyph(X + 1.0f, Y, Z, 0, 0, 0, &COLOR, S, T);
      glyph(X, Y - 1.0f, Z, 0, 0, 0, &COLOR, S, T);
      glyph(X, Y + 1.0f, Z, 0, 0, 0, &COLOR, S, T);
      glyph(X, Y, Z, COLOR.r, COLOR.g, COLOR.b, &COLOR, S, T);
      GX_BATCH_END();
    }
  }
}
#pragma pop

/* tu file DebugFontDrawLater */
#pragma push
PORT_C_BEGIN
void Gfx2DSetText(const char *TEXT);
PORT_C_END
PORT_C_ENTRY void Gfx2DSetGXColor(GXColor COLOR);
PORT_C_BEGIN
void Gfx2DSetTextPosition(f32 X, f32 Y);
void Gfx2DEndDraw(void);
void Gfx2DBeginDraw(u8 KIND);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
void Gfx2DStateBegin(void);
PORT_C_END

#pragma force_active on
// draws a line in that font through the queue for 2d
void DebugFontDrawLater(s32 X, s32 Y, GXColor COLOR, const char *TEXT) {
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x23);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(0xA);
    Gfx2DSetTextPosition((f32) X, (f32) Y);
    Gfx2DSetGXColor(COLOR);
    Gfx2DSetText(TEXT);
    Gfx2DEndDraw();
}
#pragma pop
