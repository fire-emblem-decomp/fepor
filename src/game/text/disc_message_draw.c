#include "m2c/m2c_prelude.h"
#include "game/text/disc_message_font.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gx_texobj.h"
#include "game/gxcolor.h"
#include "game/proto/text_functions.h"
#include "game/proto/gx_cache.h"
#pragma force_active off
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
void GXBegin(s32 PRIMITIVE, s32 FORMAT, u16 COUNT);
void GXClearVtxDesc(void);
void GXInitTexObj(GXTexObj *TEXTURE, void *DATA, u16 WIDTH, u16 HEIGHT, s32 FORMAT, s32 WRAP_S, s32 WRAP_T, u8 MIPMAP);
void GXLoadTexObj(GXTexObj *TEXTURE, s32 MAP);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, s32 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
#endif

// find_glyph with a pointer of another type on the way, which moves one register
static inline void find_letter(u16 CODE, Glyph **OUT) {
  Glyph *END;
  Glyph *FIRST;
  u16 WANTED;

  FIRST = (void *)MESSAGE_ROM_FONT.LETTERS;
  END = FIRST + MESSAGE_ROM_FONT.COUNT;
  WANTED = CODE;
  *OUT = RomLetterLowerBound(FIRST, END, &WANTED, RomLetterIsBelow);
  if (END == *OUT || (*OUT)->CODE != WANTED) {
    *OUT = FIRST;
  }
}

// draws a message about the disc, letter by letter
void DiscMessageDraw(GXColor *COLOR, const char *TEXT, f32 LEFT, f32 TOP, f32 DEPTH, f32 SCALE) {
#ifndef __MWERKS__
  if (MESSAGE_ROM_FONT.COUNT == 0) {
    return;
  }
#endif
  s16 X;
  s16 Y;
  s16 HEIGHT;
  s16 Z;
  s16 WIDTH;
  const char *CURSOR;
  Glyph *LETTER;
  GXTexObj TEXTURE;
  u16 CODE;
  u8 WIDE;

  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
  // the texture is the alpha, the colour is the same everywhere
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheMatColor(GX_COLOR0A0, *COLOR);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  CURSOR = TEXT;
  X = LEFT;
  Y = TOP;
  Z = DEPTH;
  WIDTH = 24.0f * SCALE;
  HEIGHT = 24.0f * SCALE;
  while (*CURSOR != 0) {
    if (*CURSOR == '\n') {
      Y += HEIGHT;
      CURSOR++;
      X = LEFT;
    } else {
      if (OSGetFontEncode() != ROM_FONT_SJIS) {
        CODE = *(u8 *)CURSOR;
        CURSOR++;
      } else if (!check_wide_letter((const u8 *)CURSOR, &WIDE)) {
        CODE = *(u8 *)CURSOR;
        CURSOR++;
      } else {
        CODE = wide_code(CURSOR);
        CURSOR += 2;
      }
      find_letter(CODE, &LETTER);
      GXInitTexObj(&TEXTURE, LETTER, ROM_FONT_SIZE, ROM_FONT_SIZE, GX_TF_I4, GX_CLAMP, GX_CLAMP, 0);
      GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
      GXBegin(GX_QUADS, GX_VTXFMT0, 4);
      GXPosition3s16(X, Y, Z);
      GXTexCoord2u8(0, 0);
      GXPosition3s16(X + WIDTH, Y, Z);
      GXTexCoord2u8(1, 0);
      GXPosition3s16(X + WIDTH, Y + HEIGHT, Z);
      GXTexCoord2u8(1, 1);
      GXPosition3s16(X, Y + HEIGHT, Z);
      GXTexCoord2u8(0, 1);
      GX_BATCH_END();
      X += (s16)(LETTER->WIDTH * SCALE);
    }
  }
}
