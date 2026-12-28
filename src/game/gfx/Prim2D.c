#include "m2c/m2c_prelude.h"
#include "game/port_text_log.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/gfx/draw_color.h"
#include "game/gfx/prim2d_strings.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/proto/Prim2D.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/text_draw.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/text_color_get.h"

// Prim2D.c, the queue of the 2d layer (see gfx2d_queue.h). a picture is drawn like this:
//   Gfx2DStateBegin, Gfx2DStateTransform, Gfx2DStatePicture, Gfx2DStateEnd
//   Gfx2DBeginDraw(GFX2D_RECT), Gfx2DSetRect, Gfx2DEndDraw, and so on for more rects with the same picture
// the functions named Gfx2DState* change the state that is being set, Gfx2DSet* the primitive added last

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
void C_MTXOrtho(f32 MATRIX[4][4], f32 TOP, f32 BOTTOM, f32 LEFT, f32 RIGHT, f32 NEAR, f32 FAR);
void GXBegin(s32 PRIMITIVE, s32 FORMAT, u16 COUNT);
void GXClearVtxDesc(void);
void GXGetScissor(u32 *LEFT, u32 *TOP, u32 *WIDTH, u32 *HEIGHT);
s32 GXGetTexObjFmt(void *TEXTURE);
u16 GXGetTexObjHeight(void *TEXTURE);
u16 GXGetTexObjWidth(void *TEXTURE);
void GXInitTexObj(TexObj *TEXTURE, void *IMAGE, u16 WIDTH, u16 HEIGHT, s32 FORMAT, s32 WRAP_S, s32 WRAP_T, u8 MIPMAP);
void GXLoadPosMtxImm(const f32 MATRIX[3][4], u32 SLOT);
void GXLoadTexMtxImm(f32 MATRIX[3][4], u32 SLOT, s32 TYPE);
void GXLoadTexObj(TexObj *TEXTURE, s32 MAP);
void GXLoadTlut(void *PALETTE, u32 SLOT);
void GXSetProjection(const f32 MATRIX[4][4], s32 TYPE);
void GXSetScissor(u32 LEFT, u32 TOP, u32 WIDTH, u32 HEIGHT);
void GXSetViewport(f32 LEFT, f32 TOP, f32 WIDTH, f32 HEIGHT, f32 NEAR, f32 FAR);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, u8 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
s32 OSGetTick();
void OSPanic(const char *FILE, s32 LINE, const char *FORMAT, ...);
void PSMTXConcat(Mtx LEFT, Mtx RIGHT, Mtx TO);
void PSMTXCopy(Mtx FROM, Mtx TO);
void PSMTXIdentity(Mtx MATRIX);
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXTrans(Mtx MATRIX, f32 X, f32 Y, f32 Z);
#ifndef __MWERKS__
int memcmp(const void *LEFT, const void *RIGHT, PORT_SIZE_T SIZE);
void *memcpy(void *TO, const void *FROM, PORT_SIZE_T SIZE);
void *memset(void *TO, int VALUE, PORT_SIZE_T SIZE);
#endif
PORT_C_END
#endif

#ifdef __MWERKS__
extern char lbl_80375044[4];
extern void *(*lbl_80375040)(u32);
#else
Gfx2D *Gfx2DQueue;
#endif
void Gfx2DDrawPrimitives(Gfx2DRec *DRAW, u8 ALPHA, s32 BRIGHTNESS);
void Gfx2DLoadState(u16 FLAGS, void *TEXTURE, void *PALETTE, u32 PALETTE_SLOT);
void Gfx2DDrawTiles(Gfx2DRec *DRAW, s32 RED, s32 GREEN, s32 BLUE, s32 ALPHA);

#define SCREEN_WIDTH 640.0f
#define SCREEN_HEIGHT 480.0f
#ifdef __MWERKS__
#define COPY_STATE(TO, FROM) MemCopyWords((u32 *)(TO), (u32 *)(FROM), sizeof(Gfx2DState))
#define COMPARE_STATES(FIRST, SECOND) MemCompareWords(FIRST, SECOND, sizeof(Gfx2DState))
#else
#define COPY_STATE(TO, FROM) memcpy(TO, FROM, sizeof(Gfx2DState))
#define COMPARE_STATES(FIRST, SECOND) memcmp(FIRST, SECOND, sizeof(Gfx2DState))
#endif

#define DEGREE 0.0174532924f

#pragma use_lmw_stmw on
#pragma force_active on

static inline Gfx2DRec *newest(void) {
  return Gfx2DQueue->head->rec;
}

static inline void set_color(u8 COLOR[4], u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  COLOR[0] = RED;
  COLOR[1] = GREEN;
  COLOR[2] = BLUE;
  COLOR[3] = ALPHA;
}

#define COPY_COLOR(TO, FROM) (TO)[0] = (FROM).r, (TO)[1] = (FROM).g, (TO)[2] = (FROM).b, (TO)[3] = (FROM).a

// the next BYTES of the queue. the original doesn't look whether they fit
static inline u8 *take_space(PORT_SIZE_T BYTES) {
#ifdef __MWERKS__
  u8 *SPACE = Gfx2DQueue->cur;
#else
  const PORT_SIZE_T ALIGNMENT = sizeof(void *);
  const PORT_SIZE_T OFFSET = Gfx2DQueue->cur - Gfx2DQueue->base;
  const PORT_SIZE_T USED = (OFFSET + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
  u8 *SPACE = Gfx2DQueue->base + USED;
  if (USED > Gfx2DQueue->size || BYTES > Gfx2DQueue->size - USED) {
    OSPanic(__FILE__, __LINE__, "2d draw queue is full");
  }
#endif
  Gfx2DQueue->cur = SPACE + BYTES;
  return SPACE;
}

#pragma defer_codegen on

// makes the queue. BYTES of 0 is the usual size
u8 *Gfx2DInit(u32 BYTES) {
  u32 SIZE;
  if (BYTES == 0) BYTES = 0xFFE0;
  SIZE = BYTES & ~7;
#ifdef __MWERKS__
  Gfx2DQueue = lbl_80375040(SIZE);
#else
  // a host's records are larger
  const u32 SCALE = (sizeof(Gfx2DRec) + 0x17) / 0x18;
  if (SIZE > (0x7FFFFFFFU - sizeof(Gfx2D)) / SCALE) {
    return NULL;
  }
  SIZE = sizeof(Gfx2D) + SIZE * SCALE;
  Gfx2DQueue = (Gfx2D *)ArenaAlloc(SIZE, lbl_802709E8 + 0x3A, 0);
  if (Gfx2DQueue == NULL) {
    return NULL;
  }
#endif
  Gfx2DQueue->base = (u8 *)Gfx2DQueue;
  Gfx2DQueue->size = SIZE;
  Gfx2DQueue->BEHIND_FAR = 1.0f;
  Gfx2DQueue->BEHIND_NEAR = 0.5f;
  Gfx2DQueue->FRONT_FAR = 0.5f;
  Gfx2DQueue->FRONT_NEAR = 0.0f;
  Gfx2DQueue->x10 = 0;
  Gfx2DQueue->x14 = 0;
  Gfx2DQueue->st.FLAGS = 0;
  Gfx2DQueue->FADE = 0xFF;
  return (u8 *)Gfx2DQueue;
}

// the parts of the depth buffer's range for what is behind the 3d scene and for what is in front of it
void Gfx2DSetDepthRanges(f32 BEHIND_FAR, f32 BEHIND_NEAR, f32 FRONT_FAR, f32 FRONT_NEAR) {
  Gfx2DQueue->BEHIND_FAR = BEHIND_FAR;
  Gfx2DQueue->BEHIND_NEAR = BEHIND_NEAR;
  Gfx2DQueue->FRONT_FAR = FRONT_FAR;
  Gfx2DQueue->FRONT_NEAR = FRONT_NEAR;
}

void Gfx2DNothing(void) {
}

// the opacity of the whole layer in this frame, but for states with GFX2D_OWN_DRAWING
void Gfx2DSetFade(s8 FADE) {
  Gfx2DQueue->FADE = FADE;
}

u8 Gfx2DGetFade(void *UNUSED_ARGUMENT) {
  return Gfx2DQueue->FADE;
}

void Gfx2DStateBegin(void) {
  Gfx2DQueue->PHASE = GFX2D_SETTING_STATE;
}

void Gfx2DStateEnd(void) {
  Gfx2DQueue->PHASE = GFX2D_STATE_READY;
}

// a texture without a palette, NULL for plain primitives
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS) {
  if (TEXTURE != NULL) {
    Gfx2DQueue->st.a = *TEXTURE;
  } else {
#ifdef __MWERKS__
    MemFillWords(&Gfx2DQueue->st.a, 0, 0x2C);
#else
    memset(&Gfx2DQueue->st.a, 0, sizeof(Gfx2DQueue->st.a));
    memset(&Gfx2DQueue->st.PALETTE, 0, sizeof(Gfx2DQueue->st.PALETTE));
#endif
    if (!(FLAGS & GFX2D_SOURCE_MASK)) {
      FLAGS &= (u16)~GFX2D_SOURCE_MASK;
      FLAGS |= GFX2D_NO_TEXTURE;
    }
  }
  Gfx2DQueue->st.PALETTE_SLOT = 0xFF;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_PICTURE_MASK;
  Gfx2DQueue->st.FLAGS |= FLAGS;
}

// a texture and its palette, which can be NULL. without a texture the primitives are plain
void Gfx2DStatePaletteTexture(Gfx2DWords8 *TEXTURE, Gfx2DWords3 *PALETTE, s32 SLOT, u16 FLAGS) {
  if (TEXTURE != NULL) {
    Gfx2DQueue->st.a = *TEXTURE;
  } else {
#ifdef __MWERKS__
    MemFillWords(&Gfx2DQueue->st.a, 0, 0x20);
#else
    memset(&Gfx2DQueue->st.a, 0, sizeof(Gfx2DQueue->st.a));
#endif
    if (!(FLAGS & GFX2D_SOURCE_MASK)) {
      FLAGS &= (u16)~GFX2D_SOURCE_MASK;
      FLAGS |= GFX2D_NO_TEXTURE;
    }
  }
  if (PALETTE != NULL) {
    s16 WITH_PALETTE = FLAGS | GFX2D_PALETTE;
    Gfx2DQueue->st.PALETTE = *PALETTE;
    Gfx2DQueue->st.PALETTE_SLOT = SLOT;
    FLAGS = WITH_PALETTE;
  } else {
#ifdef __MWERKS__
    MemFillWords(&Gfx2DQueue->st.PALETTE, 0, 0xC);
#else
    memset(&Gfx2DQueue->st.PALETTE, 0, sizeof(Gfx2DQueue->st.PALETTE));
#endif
    Gfx2DQueue->st.PALETTE_SLOT = 0xFF;
  }
  Gfx2DQueue->st.FLAGS &= ~GFX2D_PICTURE_MASK;
  Gfx2DQueue->st.FLAGS |= FLAGS;
}

// a picture out of a file of textures
void Gfx2DStatePicture(void *TEXTURES, s32 INDEX, u16 FLAGS) {
#ifdef __MWERKS__
  Gfx2DWords8 TEXTURE;
#else
  Gfx2DWords8 TEXTURE = {0};
#endif

  TexturesInitTexObj(TEXTURES, &TEXTURE, INDEX);
  Gfx2DQueue->st.a = TEXTURE;
  Gfx2DQueue->st.PALETTE_SLOT = 0xFF;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_PICTURE_MASK;
  Gfx2DQueue->st.FLAGS |= FLAGS;
}

#pragma push
// the original keeps these copies in their own registers, copy propagation would fold them
#pragma opt_propagation off
// a picture with a palette out of a file of textures. SLOT is the place for the palette in the graphics processor
void Gfx2DStatePalettePicture(void *TEXTURES, s32 INDEX, s32 SLOT, s32 STATE_FLAGS) {
#ifdef __MWERKS__
  Gfx2DWords8 TEXTURE;
  Gfx2DWords3 PALETTE;
#else
  Gfx2DWords8 TEXTURE = {0};
  Gfx2DWords3 PALETTE = {0};
#endif
  u16 FLAGS;

  TexturesInitTexObjCI(TEXTURES, &TEXTURE, &PALETTE, SLOT, INDEX);
  Gfx2DQueue->st.a = TEXTURE;
  Gfx2DQueue->st.PALETTE = PALETTE;
  FLAGS = STATE_FLAGS | GFX2D_PALETTE;
  Gfx2DQueue->st.PALETTE_SLOT = SLOT;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_PICTURE_MASK;
  Gfx2DQueue->st.FLAGS |= FLAGS;
}
#pragma pop

void Gfx2DStateMatrix(void *MATRIX, f32 DEPTH) {
  PSMTXCopy(MATRIX, Gfx2DQueue->st.MATRIX);
  Gfx2DQueue->st.DEPTH = DEPTH;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_BEHIND;
}

// the transform being set, for a caller that puts it back later. DEPTH can be NULL
char *Gfx2DGetMatrix(f32 *DEPTH) {
  if (DEPTH != NULL) {
    *DEPTH = Gfx2DQueue->st.DEPTH;
  }
  return (char *)Gfx2DQueue->st.MATRIX;
}

void Gfx2DStateTransform(f32 X, f32 Y, f32 DEPTH, f32 SCALE) {
  Mtx ZOOM;
  Mtx MATRIX;

  if (1.0f == SCALE) {
    PSMTXTrans(MATRIX, X, Y, DEPTH);
  } else {
    PSMTXScale(ZOOM, SCALE, SCALE, 1.0f);
    PSMTXTrans(MATRIX, X, Y, DEPTH);
    PSMTXConcat(MATRIX, ZOOM, MATRIX);
  }
  PSMTXCopy(MATRIX, Gfx2DQueue->st.MATRIX);
  Gfx2DQueue->st.DEPTH = DEPTH;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_BEHIND;
}

// scales and turns (in degrees) around a centre, then moves to X and Y
void Gfx2DStateTransformAround(f32 X, f32 Y, f32 DEPTH, f32 CENTER_X, f32 CENTER_Y, f32 SCALE_X, f32 SCALE_Y, f32 ANGLE) {
  Mtx SCALE;
  Mtx MOVE;
  Mtx TURN;
  Mtx FROM_ORIGIN;
  Mtx TO_ORIGIN;
  Mtx RESULT;

  PSMTXTrans(MOVE, X, Y, DEPTH);
  PSMTXScale(SCALE, SCALE_X, SCALE_Y, 1.0f);
  PSMTXRotRad(TURN, 'Z', DEGREE * ANGLE);
  PSMTXTrans(TO_ORIGIN, -CENTER_X, -CENTER_Y, 0.0f);
  PSMTXTrans(FROM_ORIGIN, CENTER_X, CENTER_Y, 0.0f);
  PSMTXConcat(SCALE, TO_ORIGIN, RESULT);
  PSMTXConcat(TURN, RESULT, RESULT);
  PSMTXConcat(FROM_ORIGIN, RESULT, RESULT);
  PSMTXConcat(MOVE, RESULT, RESULT);
  PSMTXCopy(RESULT, Gfx2DQueue->st.MATRIX);
  Gfx2DQueue->st.DEPTH = DEPTH;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_BEHIND;
}

void Gfx2DStateMoveDepth(f32 DEPTH) {
  Gfx2DQueue->st.DEPTH = Gfx2DQueue->st.DEPTH + DEPTH;
}

f32 Gfx2DGetDepth(void) {
  return Gfx2DQueue->st.DEPTH;
}

// the depth alone, the transform stays
void Gfx2DStateDepth(f32 DEPTH) {
  Gfx2DQueue->st.DEPTH = DEPTH;
}

// a function that runs before the primitives of the state are drawn, most set a clip rect
#ifdef __MWERKS__
void Gfx2DStateSetCall(Gfx2DStateCall CALL, void *ARGUMENT) {
  Gfx2DQueue->st.CALL = CALL;
  Gfx2DQueue->st.CALL_ARGUMENT = (s32)ARGUMENT;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_CALL_MASK;
  Gfx2DQueue->st.FLAGS |= GFX2D_CALL_BEFORE;
}
#else
void port_gfx2d_state_action(Gfx2DAction ACTION, void *ARGUMENT) {
  port_gfx2d_note_argument(ARGUMENT);
  Gfx2DQueue->st.CALL = ACTION;
  Gfx2DQueue->st.CALL_ARGUMENT = ARGUMENT;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_CALL_MASK;
  Gfx2DQueue->st.FLAGS |= GFX2D_CALL_BEFORE;
}
#endif

void Gfx2DStateClearCall(void) {
  Gfx2DQueue->st.CALL = 0;
  Gfx2DQueue->st.CALL_ARGUMENT = 0;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_CALL_MASK;
}

void Gfx2DStateAlpha(u8 ALPHA) {
  Gfx2DQueue->st.ALPHA = ALPHA;
}

// 0x80 leaves the colours as they are, 0x40 is half as bright
void Gfx2DStateBrightness(u8 BRIGHTNESS) {
  Gfx2DQueue->st.BRIGHTNESS = BRIGHTNESS;
}

// opaque white, no call. the texture and the transform stay
void Gfx2DStateReset(void) {
  Gfx2DQueue->PHASE = GFX2D_SETTING_STATE;
  Gfx2DQueue->st.ALPHA = 0xFF;
  Gfx2DQueue->st.BRIGHTNESS = 0x80;
  Gfx2DQueue->st.CALL = 0;
  Gfx2DQueue->st.CALL_ARGUMENT = 0;
  Gfx2DQueue->st.FLAGS &= ~GFX2D_CALL_MASK;
  Gfx2DQueue->PHASE = GFX2D_STATE_READY;
}

// the colour of the primitive with the alpha of the texture
static inline void use_texture_alpha(void) {
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

// the state of the primitives: the texture, how its coordinates are read, and the blending
void Gfx2DLoadState(u16 FLAGS, void *TEXTURE, void *PALETTE, u32 PALETTE_SLOT) {
  f32 TO_TEXTURE[3][4];
  f32 SCALE_V;
  u8 HAS_TEXTURE;

  HAS_TEXTURE = 1;
  switch (FLAGS & GFX2D_SOURCE_MASK) {
  case GFX2D_NO_TEXTURE:
    HAS_TEXTURE = 0;
    GXCacheNumTexGens(0);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    break;
  case GFX2D_TEXTURE:
    if (FLAGS & GFX2D_PALETTE) {
      GXLoadTlut(PALETTE, PALETTE_SLOT);
    }
    GXLoadTexObj(TEXTURE, GX_TEXMAP0);
    GXCacheNumTexGens(1);
    GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    break;
  case GFX2D_TEXTURE_PIXELS:
    if (FLAGS & GFX2D_PALETTE) {
      GXLoadTlut(PALETTE, PALETTE_SLOT);
    }
    GXLoadTexObj(TEXTURE, GX_TEXMAP0);
    SCALE_V = 1.0f / (f32)GXGetTexObjHeight(TEXTURE);
    PSMTXScale(TO_TEXTURE, 1.0f / (f32)GXGetTexObjWidth(TEXTURE), SCALE_V, 1.0f);
    GXLoadTexMtxImm(TO_TEXTURE, GX_TEXMTX0, GX_MTX2x4);
    GXCacheNumTexGens(1);
    GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    break;
  case GFX2D_FONT:
    GXCacheNumTexGens(1);
    GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    break;
  }
  switch (FLAGS & GFX2D_BLEND_MASK) {
  case GFX2D_OPAQUE:
    GXCacheBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
    GXCacheTevOp(GX_TEVSTAGE0, HAS_TEXTURE ? GX_MODULATE : GX_PASSCLR);
    break;
  case GFX2D_BLEND:
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    if (HAS_TEXTURE) {
      switch (GXGetTexObjFmt(TEXTURE)) {
      // a grey picture is a mask for the colour
      case GX_TF_I4:
      case GX_TF_I8:
        use_texture_alpha();
        break;
      default:
        GXCacheTevOp(GX_TEVSTAGE0, GX_MODULATE);
        break;
      }
    } else {
      GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }
    break;
  case GFX2D_ADD:
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXCacheTevOp(GX_TEVSTAGE0, HAS_TEXTURE ? GX_MODULATE : GX_PASSCLR);
    break;
  case GFX2D_SUBTRACT:
    GXCacheBlendMode(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXCacheTevOp(GX_TEVSTAGE0, HAS_TEXTURE ? GX_MODULATE : GX_PASSCLR);
    break;
  case GFX2D_MASK:
    use_texture_alpha();
    break;
  }
}

#ifdef __MWERKS__
void DebugFontDraw(Rgba8 COLOR, char *TEXT, f32 X, f32 Y, f32 Z);
// the original compiler keeps each step of the colours in a register of its own, so the steps have locals here
#define SCALE_CHANNEL(TO, CHANNEL, SCALE, SHIFT) \
  PRODUCT = (CHANNEL) * (SCALE); \
  SHIFTED = PRODUCT >> (SHIFT); \
  TO = SHIFTED
#define PACK_COLOR(TO) \
  WORD_BLUE = BLUE << 8; \
  WORD = (GREEN << 16) + WORD_BLUE; \
  WORD += OPACITY; \
  WORD_RED = RED << 24; \
  PORT_GXCOLOR_ASSIGN_WORD(TO, WORD_RED + WORD)
#define SEND_CORNER(CORNER, RED, GREEN, BLUE, ALPHA) \
  GXPosition3f32((CORNER).x, (CORNER).y, DRAW->depth); \
  GXColor4u8(RED, GREEN, BLUE, ALPHA); \
  GXTexCoord2f32((CORNER).u, (CORNER).v)
#define SEND_OWN_COLOR(CORNER, COLOR) { \
    u8 CORNER_RED = (COLOR)[0] * LIGHT >> 7; \
    u8 CORNER_GREEN = (COLOR)[1] * LIGHT >> 7; \
    u8 CORNER_BLUE = (COLOR)[2] * LIGHT >> 7; \
    SEND_CORNER(CORNER, CORNER_RED, CORNER_GREEN, CORNER_BLUE, (u32)((COLOR)[3] * ALPHA_SCALE) >> 8); \
  }
// these three light the text themselves
#define DRAW_TEXT(FUNCTION) \
  WORD_BLUE = UNLIT_BLUE << 8; \
  WORD = (UNLIT_GREEN << 16) + WORD_BLUE; \
  WORD_RED = UNLIT_RED << 24; \
  UNLIT_RED = WORD + OPACITY; \
  PORT_GXCOLOR_ASSIGN_WORD(BOTTOM, WORD_RED + UNLIT_RED); \
  TOP.r = DRAW->text.TOP_COLOR[0]; \
  TOP.g = DRAW->text.TOP_COLOR[1]; \
  TOP.b = DRAW->text.TOP_COLOR[2]; \
  TOP.a = DRAW->text.TOP_COLOR[3] * ALPHA_SCALE >> 8; \
  FUNCTION(DRAW->text.x, DRAW->text.y, DRAW->depth, DRAW->text.SCALE, DRAW->text.SLANT, DRAW->text.SHADOW, \
    DRAW->text.OUTLINE, BRIGHTNESS, (sptr)&TOP, (sptr)&BOTTOM, (sptr)(&DRAW->text + 1))

static inline void draw_plain_text(Gfx2DRec *DRAW, Rgba8 TOP, Rgba8 BOTTOM) {
  TextDrawPlain(&TOP, &BOTTOM, (char *)(&DRAW->text + 1), DRAW->text.x, DRAW->text.y, DRAW->depth, DRAW->text.SCALE);
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
// draws the primitives of a state, the one queued last first
void Gfx2DDrawPrimitives(Gfx2DRec *DRAW, u8 ALPHA, s32 BRIGHTNESS) {
  Rgba8 TOP;
  Rgba8 BOTTOM;
  s32 SHIFTED;
  u8 LIGHT;
  u8 UNLIT_GREEN;
  s32 ALPHA_SCALE;
  s32 UNLIT_RED;
  s32 PRODUCT;
  u8 RED;
  u8 GREEN;
  u32 WORD_BLUE;
  u8 BLUE;
  u8 UNLIT_BLUE;
  u8 OPACITY;
  u32 WORD;
  u32 WORD_RED;

  LIGHT = BRIGHTNESS;
  ALPHA_SCALE = ALPHA + 1;
  for (; DRAW != NULL; DRAW = DRAW->next) {
    UNLIT_RED = DRAW->color.col[0];
    UNLIT_GREEN = DRAW->color.col[1];
    UNLIT_BLUE = DRAW->color.col[2];
    SCALE_CHANNEL(RED, UNLIT_RED, LIGHT, 7);
    SCALE_CHANNEL(GREEN, UNLIT_GREEN, LIGHT, 7);
    SCALE_CHANNEL(BLUE, UNLIT_BLUE, LIGHT, 7);
    SCALE_CHANNEL(OPACITY, DRAW->color.col[3], ALPHA_SCALE, 8);
    switch (DRAW->type) {
    case GFX2D_RECT:
      GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
      GXPosition3f32(DRAW->quad.v[0].x, DRAW->quad.v[0].y, DRAW->depth);
      GXColor4u8(RED, GREEN, BLUE, OPACITY);
      GXTexCoord2f32(DRAW->quad.v[0].u, DRAW->quad.v[0].v);
      GXPosition3f32(DRAW->quad.v[1].x, DRAW->quad.v[0].y, DRAW->depth);
      GXColor4u8(RED, GREEN, BLUE, OPACITY);
      GXTexCoord2f32(DRAW->quad.v[1].u, DRAW->quad.v[0].v);
      GXPosition3f32(DRAW->quad.v[0].x, DRAW->quad.v[1].y, DRAW->depth);
      GXColor4u8(RED, GREEN, BLUE, OPACITY);
      GXTexCoord2f32(DRAW->quad.v[0].u, DRAW->quad.v[1].v);
      GXPosition3f32(DRAW->quad.v[1].x, DRAW->quad.v[1].y, DRAW->depth);
      GXColor4u8(RED, GREEN, BLUE, OPACITY);
      GXTexCoord2f32(DRAW->quad.v[1].u, DRAW->quad.v[1].v);
      break;
    case GFX2D_QUAD:
      GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
      SEND_CORNER(DRAW->quad.v[0], RED, GREEN, BLUE, OPACITY);
      SEND_CORNER(DRAW->quad.v[2], RED, GREEN, BLUE, OPACITY);
      SEND_CORNER(DRAW->quad.v[3], RED, GREEN, BLUE, OPACITY);
      SEND_CORNER(DRAW->quad.v[1], RED, GREEN, BLUE, OPACITY);
      break;
    case GFX2D_COLOR_QUAD:
      GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
      SEND_CORNER(DRAW->quad.v[0], RED, GREEN, BLUE, (u32)(DRAW->color.col[3] * ALPHA_SCALE) >> 8);
      SEND_OWN_COLOR(DRAW->quad.v[2], DRAW->quad.corner[0]);
      SEND_OWN_COLOR(DRAW->quad.v[3], DRAW->quad.corner[1]);
      SEND_OWN_COLOR(DRAW->quad.v[1], DRAW->quad.corner[2]);
      break;
    case GFX2D_LINE:
      OPACITY = (u32)PRODUCT >> 8;
      GXBegin(GX_LINES, GX_VTXFMT0, 2);
      SEND_CORNER(DRAW->quad.v[0], RED, GREEN, BLUE, OPACITY);
      SEND_CORNER(DRAW->quad.v[1], RED, GREEN, BLUE, OPACITY);
      break;
    case GFX2D_TEXT_PLAIN:
      PACK_COLOR(BOTTOM);
      TOP.r = DRAW->text.TOP_COLOR[0] * LIGHT >> 7;
      TOP.g = DRAW->text.TOP_COLOR[1] * LIGHT >> 7;
      TOP.b = DRAW->text.TOP_COLOR[2] * LIGHT >> 7;
      TOP.a = DRAW->text.TOP_COLOR[3] * ALPHA_SCALE >> 8;
      draw_plain_text(DRAW, TOP, BOTTOM);
      break;
    case GFX2D_TEXT_DEBUG:
      PACK_COLOR(BOTTOM);
      DebugFontDraw(BOTTOM, (char *)(&DRAW->text + 1), DRAW->text.x, DRAW->text.y, DRAW->depth);
      break;
    case GFX2D_TEXT:
      DRAW_TEXT(TextDrawDefault);
      break;
    case GFX2D_TEXT_TALK:
      DRAW_TEXT(TextDrawTalk);
      break;
    case GFX2D_TEXT_BIG_KANA:
      DRAW_TEXT(TextDrawBigKana);
      break;
    case GFX2D_TILES:
      Gfx2DDrawTiles(DRAW, RED, GREEN, BLUE, OPACITY);
      break;
    case GFX2D_CALL:
      DRAW->CALLBACK.FUNCTION(DRAW->CALLBACK.ARGUMENT);
      break;
    }
  }
}
#pragma pop
#else
#include "game/proto/debug_font.h"

static Rgba8 draw_color(const u8 COLOR[4], u8 ALPHA, u8 BRIGHTNESS) {
  Rgba8 RESULT;
  RESULT.r = (COLOR[0] * BRIGHTNESS) >> 7;
  RESULT.g = (COLOR[1] * BRIGHTNESS) >> 7;
  RESULT.b = (COLOR[2] * BRIGHTNESS) >> 7;
  RESULT.a = (COLOR[3] * (ALPHA + 1)) >> 8;
  return RESULT;
}

static void draw_vertex(Gfx2DVert VERTEX, f32 DEPTH, Rgba8 COLOR) {
  GXPosition3f32(VERTEX.x, VERTEX.y, DEPTH);
  GXColor4u8(COLOR.r, COLOR.g, COLOR.b, COLOR.a);
  GXTexCoord2f32(VERTEX.u, VERTEX.v);
}

static void draw_text(Gfx2DRec *DRAW, Rgba8 COLOR, u8 ALPHA, u8 BRIGHTNESS) {
  Gfx2DText *TEXT = &DRAW->text;
  if (TEXT->STRING == NULL) {
    return;
  }
  if (DRAW->type == GFX2D_TEXT_DEBUG) {
    const GXColor GX = {COLOR.r, COLOR.g, COLOR.b, COLOR.a};
    DebugFontDraw(GX, TEXT->STRING, TEXT->x, TEXT->y, DRAW->depth);
    return;
  }
  Rgba8 SECOND = draw_color(TEXT->TOP_COLOR, ALPHA, BRIGHTNESS);
  if (DRAW->type == GFX2D_TEXT_PLAIN) {
    TextDrawPlain(&SECOND, &COLOR, TEXT->STRING, TEXT->x, TEXT->y, DRAW->depth, TEXT->SCALE);
    return;
  }
  COLOR.r = DRAW->color.col[0];
  COLOR.g = DRAW->color.col[1];
  COLOR.b = DRAW->color.col[2];
  SECOND.r = TEXT->TOP_COLOR[0];
  SECOND.g = TEXT->TOP_COLOR[1];
  SECOND.b = TEXT->TOP_COLOR[2];
  void (*DRAW_TEXT)(f32, f32, f32, f32, f32, s32, s32, s32, sptr, sptr, sptr) =
    DRAW->type == GFX2D_TEXT ? TextDrawDefault : DRAW->type == GFX2D_TEXT_TALK ? TextDrawTalk : TextDrawBigKana;
  DRAW_TEXT(TEXT->x, TEXT->y, DRAW->depth, TEXT->SCALE, TEXT->SLANT, TEXT->SHADOW, TEXT->OUTLINE,
            BRIGHTNESS, (sptr)&SECOND, (sptr)&COLOR, (sptr)TEXT->STRING);
}

// the transform of the node being drawn, read by banner_side
static const f32 (*NODE_MTX)[4];
// the state of the node being drawn, its texture tells a still or a map from scenery
static const Gfx2DState *NODE_STATE;
// graphics.widescreen_backgrounds off. set by a full screen picture, for the rest of its frame and all of the next one
// what is drawn is cut to the 4:3 frame (depth tested pieces such as the talk box are queued before their picture)
static s32 FRAME_43;
static s32 FRAME_43_BEFORE;

// the corners of a rect in strip order (upper left, upper right, lower left, lower right) and their colours
typedef struct {
  Gfx2DVert V[4];
  Rgba8 C[4];
} Rect2D;

static Gfx2DVert vertex(f32 X, f32 Y, f32 U, f32 V) {
  Gfx2DVert RESULT;
  RESULT.x = X;
  RESULT.y = Y;
  RESULT.u = U;
  RESULT.v = V;
  return RESULT;
}

static void draw_rect(const Rect2D *R, f32 DEPTH) {
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
  for (s32 i = 0; i < 4; ++i) {
    draw_vertex(R->V[i], DEPTH, R->C[i]);
  }
  GX_BATCH_END();
}

// a rect that spans the whole 608 wide picture, such as a backdrop or a fade, also covers the bars of a wider one. the
// middle is drawn as queued. each bar gets the nearest part of the art mirrored across the edge, with the colours of that
// edge, so a backdrop shows no smeared edge texels. a thin band (the status screen's header, a rule or a bar) carries its
// plates and ornaments in the art, which a mirror would show again beyond the edge, so a band gets its edge column stretched
// across the bar instead, and so does a picture with text in it (PORT_WIDE_PLAIN_STRIPS)
#define STRIP_BAND_HEIGHT 96.0f

static void draw_strips(const Rect2D *R, f32 DEPTH, s32 TILED) {
  // a tiled layer's texture repeats, so it carries straight on, which is a mirror factor of -1
  const f32 MIRROR = TILED ? -1.0f : R->V[2].y - R->V[0].y <= STRIP_BAND_HEIGHT || PORT_WIDE_PLAIN_STRIPS() ? 0.0f : 1.0f;
  const f32 X0 = R->V[0].x;
  const f32 X1 = R->V[1].x;
  const f32 LEFT = PORT_2D_LEFT(X0);
  const f32 RIGHT = PORT_2D_RIGHT(X1);
  const f32 LEFT_PAD = X0 - LEFT;
  const f32 RIGHT_PAD = RIGHT - X1;
  const f32 SPAN = X1 - X0;
  const Gfx2DVert *Q = R->V;
  Rect2D S;
  // the change of the texture coordinates along x for the top row and the bottom row
  const f32 TOP_U = MIRROR * (Q[1].u - Q[0].u) / SPAN;
  const f32 TOP_V = MIRROR * (Q[1].v - Q[0].v) / SPAN;
  const f32 BOTTOM_U = MIRROR * (Q[3].u - Q[2].u) / SPAN;
  const f32 BOTTOM_V = MIRROR * (Q[3].v - Q[2].v) / SPAN;
  S.V[0] = vertex(LEFT, Q[0].y, Q[0].u + TOP_U * LEFT_PAD, Q[0].v + TOP_V * LEFT_PAD);
  S.V[1] = Q[0];
  S.V[2] = vertex(LEFT, Q[2].y, Q[2].u + BOTTOM_U * LEFT_PAD, Q[2].v + BOTTOM_V * LEFT_PAD);
  S.V[3] = Q[2];
  S.C[0] = S.C[1] = R->C[0];
  S.C[2] = S.C[3] = R->C[2];
  draw_rect(&S, DEPTH);
  S.V[0] = Q[1];
  S.V[1] = vertex(RIGHT, Q[1].y, Q[1].u - TOP_U * RIGHT_PAD, Q[1].v - TOP_V * RIGHT_PAD);
  S.V[2] = Q[3];
  S.V[3] = vertex(RIGHT, Q[3].y, Q[3].u - BOTTOM_U * RIGHT_PAD, Q[3].v - BOTTOM_V * RIGHT_PAD);
  S.C[0] = S.C[1] = R->C[1];
  S.C[2] = S.C[3] = R->C[3];
  draw_rect(&S, DEPTH);
  PORT_WIDE_STRIP_DRAWN();
}

#define CUTOUT_RUN 40.0f

static Rgba8 shaded(Rgba8 COLOR, f32 SHADE, f32 ALPHA) {
  COLOR.r = (u8)(COLOR.r * SHADE);
  COLOR.g = (u8)(COLOR.g * SHADE);
  COLOR.b = (u8)(COLOR.b * SHADE);
  COLOR.a = (u8)(COLOR.a * ALPHA);
  return COLOR;
}

// a side past a picture's largest zoom is a soft wash in the tones of the art's edge columns, so that nothing in the
// art shows twice. it lies over the art's outer TONE_FEATHER and fades into it
#define TONE_ROWS 29
#define TONE_FEATHER 64.0f
#define TONE_NEAR 0.8f
#define TONE_FAR 0.3f

// the wash on both sides of the art, which lies from X to X + W and from Y to Y + H, between the rows Y0 and Y1, out to LEFT
// and RIGHT. all in the node's coordinates
static void draw_tone_sides(const Rect2D *R, f32 DEPTH, f32 X, f32 Y, f32 W, f32 H, f32 LEFT, f32 RIGHT, f32 Y0, f32 Y1) {
  static const f32 ALPHA[4] = {1.0f, 0.74f, 0.26f, 0.0f};
  f32 ROWS[TONE_ROWS];
  unsigned char TONES[2][TONE_ROWS][3];
  if (NODE_STATE == NULL || W <= 0.0f || H <= 0.0f) return;
  for (s32 i = 0; i < TONE_ROWS; ++i) ROWS[i] = (Y0 + (Y1 - Y0) * i / (TONE_ROWS - 1) - Y) / H;
  if (!PORT_WIDE_TONES(&NODE_STATE->a, 0, ROWS, TONE_ROWS, TONES[0]) || !PORT_WIDE_TONES(&NODE_STATE->a, 1, ROWS, TONE_ROWS, TONES[1])) {
    memset(TONES, 0, sizeof(TONES));
  }
  // untextured and blended, then back to the node's own state
  Gfx2DLoadState(GFX2D_BLEND | GFX2D_NO_TEXTURE, NULL, NULL, 0);
  for (s32 SIDE = 0; SIDE < 2; ++SIDE) {
    const f32 DIR = SIDE == 0 ? -1.0f : 1.0f;
    const f32 SEAM = SIDE == 0 ? X : X + W;
    const f32 OUTER = SIDE == 0 ? LEFT : RIGHT;
    // a panning picture can be short at one side only
    if (DIR * (OUTER - SEAM) <= 0.5f) continue;
    // from the screen's edge to the seam, then into the art
    const f32 AT[5] = {OUTER, SEAM, SEAM - DIR * TONE_FEATHER / 3.0f, SEAM - DIR * TONE_FEATHER * 2.0f / 3.0f, SEAM - DIR * TONE_FEATHER};
    const f32 SHADE[5] = {TONE_FAR, TONE_NEAR, TONE_NEAR, TONE_NEAR, TONE_NEAR};
    const f32 OPACITY[5] = {1.0f, ALPHA[0], ALPHA[1], ALPHA[2], ALPHA[3]};
    for (s32 PART = 0; PART < 4; ++PART) {
      for (s32 i = 0; i < TONE_ROWS - 1; ++i) {
        Rect2D S;
        for (s32 K = 0; K < 4; ++K) {
          // the strip order is left before right, AT runs rightwards on the left side and leftwards on the right one
          const s32 END = PART + (SIDE == 0 ? K & 1 : !(K & 1));
          const s32 ROW = i + (K >> 1);
          const Rgba8 *C = &R->C[SIDE];
          Rgba8 TONE;
          TONE.r = (u8)(TONES[SIDE][ROW][0] * C->r / 255);
          TONE.g = (u8)(TONES[SIDE][ROW][1] * C->g / 255);
          TONE.b = (u8)(TONES[SIDE][ROW][2] * C->b / 255);
          TONE.a = C->a;
          S.V[K] = vertex(AT[END], Y0 + (Y1 - Y0) * ROW / (TONE_ROWS - 1), 0.0f, 0.0f);
          S.C[K] = shaded(TONE, SHADE[END], OPACITY[END]);
        }
        draw_rect(&S, DEPTH);
      }
    }
  }
  Gfx2DLoadState(NODE_STATE->FLAGS, (void *)&NODE_STATE->a, (void *)&NODE_STATE->PALETTE, NODE_STATE->PALETTE_SLOT);
}

// the sides of a still, a world map or a cutout, whose figures and names a mirror would show again or backwards. a still or a map
// gets the wash of its edge tones, a cutout's edge goes on a short way until it is transparent
static void draw_still_sides_to(const Rect2D *R, f32 DEPTH, s32 CUTOUT, f32 LEFT, f32 RIGHT) {
  const Gfx2DVert *Q = R->V;
  const f32 X0 = Q[0].x;
  const f32 X1 = Q[1].x;
  if (!CUTOUT) {
    draw_tone_sides(R, DEPTH, X0, Q[0].y, X1 - X0, Q[2].y - Q[0].y, LEFT, RIGHT, Q[0].y, Q[2].y);
    return;
  }
  for (s32 SIDE = 0; SIDE < 2; ++SIDE) {
    const f32 SEAM = SIDE == 0 ? X0 : X1;
    const f32 OUTER = SIDE == 0 ? LEFT : RIGHT;
    const s32 TOP = SIDE == 0 ? 0 : 1;
    const s32 BOTTOM = TOP + 2;
    // a cutout's figure only goes on a short way, a longer run of its edge column reads as a smear
    const f32 X[2] = {SEAM, SEAM + (OUTER - SEAM < -CUTOUT_RUN ? -CUTOUT_RUN
                                    : OUTER - SEAM > CUTOUT_RUN ? CUTOUT_RUN : OUTER - SEAM)};
    Rect2D S;
    for (s32 END = 0; END < 2; ++END) {
      // the strip order is left before right, so the outer column comes first on the left side
      const s32 COLUMN = SIDE == 0 ? 1 - END : END;
      for (s32 ROW = 0; ROW < 2; ++ROW) {
        const Gfx2DVert A = Q[ROW == 0 ? TOP : BOTTOM];
        S.V[ROW * 2 + END] = vertex(X[COLUMN], A.y, A.u, A.v);
        S.C[ROW * 2 + END] = shaded(R->C[ROW == 0 ? TOP : BOTTOM], 1.0f, COLUMN == 0 ? 1.0f : 0.0f);
      }
    }
    draw_rect(&S, DEPTH);
  }
}

static void draw_still_sides(const Rect2D *R, f32 DEPTH, s32 CUTOUT) {
  draw_still_sides_to(R, DEPTH, CUTOUT, PORT_2D_LEFT(R->V[0].x), PORT_2D_RIGHT(R->V[1].x));
}

// a panning picture already covers the wide screen, except past the most it may grow (wider than 32:9 here and there),
// where soft sides fill the rest as for a still. the rect is in the picture's own coordinates, the node's matrix places
// it
static void draw_pan(const Rect2D *R, f32 DEPTH) {
  draw_rect(R, DEPTH);
  if (NODE_MTX == NULL || NODE_MTX[0][0] <= 0.0f) return;
  const f32 SCALE = NODE_MTX[0][0];
  const f32 LEFT = (PORT_2D_LEFT(0.0f) - NODE_MTX[0][3]) / SCALE;
  const f32 RIGHT = (PORT_2D_RIGHT(608.0f) - NODE_MTX[0][3]) / SCALE;
  if (LEFT < R->V[0].x - 1.0f || RIGHT > R->V[1].x + 1.0f) {
    draw_still_sides_to(R, DEPTH, 0, LEFT < R->V[0].x ? LEFT : R->V[0].x, RIGHT > R->V[1].x ? RIGHT : R->V[1].x);
  }
}

// most menus have a banner of rails across the top, two mirrored halves of 304 with no end pieces, which ends with the
// 4:3 frame. a textured rect of that shape and place goes on to its edge in tiles mirrored against the one inside it
#define BANNER_WIDTH 304.0f
#define BANNER_TOP 100.0f
// the columns at a half's outer end that hold only the rails. the achievements header has an ornament further in, so
// the tiles past the 4:3 frame are no wider than this and go back and forth over them
#define BANNER_PLAIN 96.0f

// -1 for the left half of a banner, 1 for the right half, else 0
static s32 banner_side(const Rect2D *R) {
  const f32 HEIGHT = R->V[2].y - R->V[0].y;
  f32 X;
  f32 Y;
  if (PORT_2D_RIGHT(0.0f) == 0.0f || NODE_MTX == NULL || (HEIGHT != 56.0f && HEIGHT != 64.0f) ||
      R->V[1].x - R->V[0].x != BANNER_WIDTH || R->V[2].x != R->V[0].x || R->V[3].x != R->V[1].x ||
      R->V[0].y != R->V[1].y || R->V[2].y != R->V[3].y || R->V[0].u == R->V[1].u) {
    return 0;
  }
  if (NODE_MTX[0][0] != 1.0f || NODE_MTX[0][1] != 0.0f || NODE_MTX[1][0] != 0.0f || NODE_MTX[1][1] != 1.0f) {
    return 0;
  }
  X = R->V[0].x + NODE_MTX[0][3];
  Y = R->V[0].y + NODE_MTX[1][3];
  // a banner that slides in from above the screen is widened on the way
  if (Y <= -HEIGHT || Y > BANNER_TOP) {
    return 0;
  }
  return X == 0.0f ? -1 : X == BANNER_WIDTH ? 1 : 0;
}

static void draw_banner_edge(const Rect2D *R, s32 SIDE, f32 DEPTH) {
  // the corners at the half's outer end, top and bottom, and the ones across from them
  const s32 OUTER[2] = {SIDE < 0 ? 0 : 1, SIDE < 0 ? 2 : 3};
  const s32 ACROSS[2] = {SIDE < 0 ? 1 : 0, SIDE < 0 ? 3 : 2};
  f32 OUT = 0.0f;
  s32 MIRRORED = 1;
  for (; OUT < PORT_2D_RIGHT(0.0f); OUT += BANNER_PLAIN, MIRRORED = !MIRRORED) {
    const f32 STEP = PORT_2D_RIGHT(0.0f) - OUT < BANNER_PLAIN ? PORT_2D_RIGHT(0.0f) - OUT : BANNER_PLAIN;
    // the share of the half's texture, counted from its outer end, at the tile's two ends
    const f32 NEAR = MIRRORED ? 0.0f : BANNER_PLAIN / BANNER_WIDTH;
    const f32 FAR = MIRRORED ? STEP / BANNER_WIDTH : (BANNER_PLAIN - STEP) / BANNER_WIDTH;
    Rect2D S;
    s32 ROW;
    for (ROW = 0; ROW < 2; ++ROW) {
      const Gfx2DVert A = R->V[OUTER[ROW]];
      const Gfx2DVert B = R->V[ACROSS[ROW]];
      const f32 X = A.x + (f32)SIDE * OUT;
      const Gfx2DVert INNER = vertex(X, A.y, A.u + (B.u - A.u) * NEAR, A.v + (B.v - A.v) * NEAR);
      const Gfx2DVert END = vertex(X + (f32)SIDE * STEP, A.y, A.u + (B.u - A.u) * FAR, A.v + (B.v - A.v) * FAR);
      S.V[ROW * 2] = SIDE < 0 ? END : INNER;
      S.V[ROW * 2 + 1] = SIDE < 0 ? INNER : END;
      S.C[ROW * 2] = S.C[ROW * 2 + 1] = R->C[OUTER[ROW]];
    }
    draw_rect(&S, DEPTH);
  }
}

// an event picture of scenery fills a wide picture by itself, scaled in its own shape, so no part of it is mirrored.
// a conversation's background is 608 x 296 and the talk box covers the rest of the 4:3 frame, so the picture goes on
// behind and beside the box, and when it gets taller than the screen the cut comes off the top, which keeps the eye
// level of the scene. a 608 x 448 picture is cut at the top and bottom alike. past FILL_MAX_ZOOM (21:9) neither grows
// any more and the wash of draw_tone_sides fills the rest
#define TALK_PICTURE_H 296.0f
#define FILL_SCREEN_H 448.0f
#define FILL_MAX_ZOOM 1.8f
// an event still has figures near its edges, so it grows no more than at 16:9
#define STILL_MAX_ZOOM 1.32f
#define FILL_FLOOR_SHADE 0.12f
// the black strip at the top of a room's art, and where its ramp into the room ends
#define ROOM_STRIP_H 33.0f
#define ROOM_STRIP_END 50.0f

// where the picture lands
typedef struct {
  f32 X;
  f32 Y;
  f32 W;
  f32 H;
} FillPlace;

static Gfx2DVert fill_vertex(const Rect2D *R, const FillPlace *P, f32 X, f32 Y, f32 ROW) {
  const Gfx2DVert *Q = R->V;
  const f32 S = (X - P->X) / P->W;
  return vertex(X, Y, Q[0].u + (Q[1].u - Q[0].u) * S, Q[0].v + (Q[2].v - Q[0].v) * ROW);
}

// one channel of the four corner colours at a share of the rect's width and height
static f32 fill_channel(u8 TL, u8 TR, u8 BL, u8 BR, f32 S, f32 T) {
  return (TL + (TR - TL) * S) * (1.0f - T) + (BL + (BR - BL) * S) * T;
}

static Rgba8 fill_colour(const Rect2D *R, f32 S, f32 T, f32 SHADE, f32 ALPHA) {
  const Rgba8 *C = R->C;
  Rgba8 RESULT;
  RESULT.r = (u8)(fill_channel(C[0].r, C[1].r, C[2].r, C[3].r, S, T) * SHADE);
  RESULT.g = (u8)(fill_channel(C[0].g, C[1].g, C[2].g, C[3].g, S, T) * SHADE);
  RESULT.b = (u8)(fill_channel(C[0].b, C[1].b, C[2].b, C[3].b, S, T) * SHADE);
  RESULT.a = (u8)(fill_channel(C[0].a, C[1].a, C[2].a, C[3].a, S, T) * ALPHA);
  return RESULT;
}

// a band of the placed picture from X0 to X1 and Y0 to Y1. ROW0 and ROW1 are the shares of its height that show at
// Y0 and Y1, the shades and alphas are the factors at the four edges
static Rect2D fill_band(const Rect2D *R, const FillPlace *P, f32 X0, f32 X1, f32 Y0, f32 Y1, f32 ROW0, f32 ROW1, f32 SHADE0, f32 SHADE1,
                        f32 ALPHA_LEFT, f32 ALPHA_RIGHT) {
  Rect2D S;
  for (s32 i = 0; i < 4; ++i) {
    const s32 RIGHT = i & 1;
    const s32 LOW = i >> 1;
    const f32 X = RIGHT ? X1 : X0;
    const f32 ROW = LOW ? ROW1 : ROW0;
    const f32 ACROSS = (X - P->X) / P->W;
    S.V[i] = fill_vertex(R, P, X, LOW ? Y1 : Y0, ROW);
    S.C[i] = fill_colour(R, ACROSS < 0.0f ? 0.0f : ACROSS > 1.0f ? 1.0f : ACROSS, ROW, LOW ? SHADE1 : SHADE0,
                         RIGHT ? ALPHA_RIGHT : ALPHA_LEFT);
  }
  return S;
}

// the placed picture from Y0 to Y1. a room with a black top strip starts under the strip and comes in over its ramp, so
// the strip keeps its height and the room under it is what gets scaled
static void draw_fill(const Rect2D *R, const FillPlace *P, f32 Y0, f32 Y1, s32 STRIP, f32 DEPTH) {
  const f32 TOP = R->V[0].y;
  const f32 EDGE[3] = {STRIP ? TOP + ROOM_STRIP_H : Y0, STRIP ? TOP + ROOM_STRIP_END : Y0, Y1};
  for (s32 i = STRIP ? 0 : 1; i < 2; ++i) {
    Rect2D S = fill_band(R, P, P->X, P->X + P->W, EDGE[i], EDGE[i + 1], (EDGE[i] - P->Y) / P->H, (EDGE[i + 1] - P->Y) / P->H,
                         1.0f, 1.0f, 1.0f, 1.0f);
    if (i == 0) S.C[0].a = S.C[1].a = 0;
    draw_rect(&S, DEPTH);
  }
}

// TOP_SHARE is the part of a cut that comes off the top of the picture
static void draw_picture_fill(const Rect2D *R, f32 DEPTH, s32 STRIP, f32 TOP_SHARE, f32 MAX_ZOOM) {
  const s32 TALK = R->V[2].y - R->V[0].y == TALK_PICTURE_H;
  const f32 PICTURE_H = R->V[2].y - R->V[0].y;
  const Gfx2DVert *Q = R->V;
  const f32 X0 = Q[0].x;
  const f32 X1 = Q[1].x;
  const f32 LEFT = PORT_2D_LEFT(X0);
  const f32 RIGHT = PORT_2D_RIGHT(X1);
  const f32 FULL = (RIGHT - LEFT) / (X1 - X0);
  const f32 ZOOM = FULL < MAX_ZOOM ? FULL : MAX_ZOOM;
  FillPlace P;
  P.W = (X1 - X0) * ZOOM;
  P.H = PICTURE_H * ZOOM;
  P.X = (X0 + X1 - P.W) * 0.5f;
  P.Y = Q[0].y - (P.H > FILL_SCREEN_H ? (P.H - FILL_SCREEN_H) * TOP_SHARE : 0.0f);
  const f32 BOTTOM = P.Y + P.H;
  const f32 END = Q[0].y + FILL_SCREEN_H;
  Rect2D S;
  draw_fill(R, &P, P.Y, BOTTOM, STRIP, DEPTH);
  if (BOTTOM < END) {
    // the rows under the picture are its last ones drawn out, fading into the dark beside the box
    S = fill_band(R, &P, P.X, P.X + P.W, BOTTOM, END, 1.0f, 0.99f, 1.0f, FILL_FLOOR_SHADE, 1.0f, 1.0f);
    draw_rect(&S, DEPTH);
  }
  if (ZOOM < FULL) draw_tone_sides(R, DEPTH, P.X, P.Y, P.W, P.H, LEFT, RIGHT, Q[0].y, END);
  if (STRIP) {
    // the strip itself is the art's own rows at their height, only stretched sideways
    FillPlace O = P;
    O.X = LEFT;
    O.Y = Q[0].y;
    O.W = RIGHT - LEFT;
    O.H = PICTURE_H;
    S = fill_band(R, &O, LEFT, RIGHT, Q[0].y, Q[0].y + ROOM_STRIP_H, 0.0f, ROOM_STRIP_H / PICTURE_H, 1.0f, 1.0f, 1.0f, 1.0f);
    draw_rect(&S, DEPTH);
  }
  if (TALK && PORT_WIDE_TALK_BOX_SHOWN()) {
    // the box lets a little of what is behind it through, at its middle seam above all. that was black
    S = fill_band(R, &P, X0, X1, Q[0].y + TALK_PICTURE_H, END, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    draw_rect(&S, DEPTH);
  }
  if (TALK) PORT_WIDE_COUNT(FEPOR_WIDE_TALK_SCENE);
}

// a layer of the menu backdrop covers the wide picture by itself, its texture stretched sideways
static void draw_stretched(const Rect2D *R, f32 DEPTH) {
  Rect2D S = *R;
  S.V[0].x = S.V[2].x = PORT_2D_LEFT(R->V[0].x);
  S.V[1].x = S.V[3].x = PORT_2D_RIGHT(R->V[1].x);
  draw_rect(&S, DEPTH);
}

// the screen adjustment page's test card has a grid line every 16 pixels. a mirror would show its icons and colour bars
// a second time, so each side repeats the columns from 18 to 34, which hold only the grid. their line is at column 32,
// so a tile starts 2 past a multiple of 16 to carry the grid on in step
#define GRID_STEP 16.0f
#define GRID_SLICE 18.0f
#define GRID_PHASE 2.0f

static void draw_grid_sides(const Rect2D *R, f32 DEPTH) {
  const Gfx2DVert *Q = R->V;
  const f32 DU = (Q[1].u - Q[0].u) / (Q[1].x - Q[0].x);
  const f32 SPAN[2][2] = {{PORT_2D_LEFT(Q[0].x), Q[0].x}, {Q[1].x, PORT_2D_RIGHT(Q[1].x)}};
  for (s32 SIDE = 0; SIDE < 2; ++SIDE) {
    f32 AT = GRID_PHASE;
    while (AT > SPAN[SIDE][0]) AT -= GRID_STEP;
    for (; AT < SPAN[SIDE][1]; AT += GRID_STEP) {
      const f32 X0 = AT > SPAN[SIDE][0] ? AT : SPAN[SIDE][0];
      const f32 X1 = AT + GRID_STEP < SPAN[SIDE][1] ? AT + GRID_STEP : SPAN[SIDE][1];
      if (X1 <= X0) continue;
      Rect2D S;
      for (s32 i = 0; i < 4; ++i) {
        const f32 X = (i & 1) ? X1 : X0;
        S.V[i] = vertex(X, Q[i].y, Q[0].u + DU * (GRID_SLICE + X - AT), Q[i].v);
        S.C[i] = R->C[i];
      }
      draw_rect(&S, DEPTH);
    }
  }
}

static s32 talk_picture(const Rect2D *R) {
  return R->V[0].y == 0.0f && R->V[2].y == TALK_PICTURE_H && R->V[1].x - R->V[0].x == 608.0f;
}

// a whole screen picture of scenery. a screen with words in its picture keeps the edge column beside it
static s32 room_picture(const Rect2D *R) {
  return R->V[0].y == 0.0f && R->V[2].y == FILL_SCREEN_H && R->V[1].x - R->V[0].x == 608.0f && !PORT_WIDE_PLAIN_STRIPS();
}

// true when the queued rect, under its node's transform, is as large as a full screen picture (a conversation's is 296 tall)
static s32 full_screen_size(const Rect2D *R) {
  const f32 SX = NODE_MTX == NULL ? 1.0f : NODE_MTX[0][0];
  const f32 SY = NODE_MTX == NULL ? 1.0f : NODE_MTX[1][1];
  return (R->V[1].x - R->V[0].x) * SX > 607.0f && (R->V[2].y - R->V[0].y) * SY > 295.0f;
}

// black over everything beside the 4:3 frame, at the picture's depth. it is the picture's own draw with a black vertex colour
// and one texel from its middle, so no state changes and it fades as the picture does
static void draw_bars(const Rect2D *R, f32 DEPTH) {
  const Gfx2DVert *Q = R->V;
  const f32 SX = NODE_MTX == NULL ? 1.0f : NODE_MTX[0][0];
  const f32 SY = NODE_MTX == NULL ? 1.0f : NODE_MTX[1][1];
  const f32 TX = NODE_MTX == NULL ? 0.0f : NODE_MTX[0][3];
  const f32 TY = NODE_MTX == NULL ? 0.0f : NODE_MTX[1][3];
  const f32 SPAN[2][2] = {{PORT_2D_LEFT(0.0f), 0.0f}, {608.0f, PORT_2D_RIGHT(608.0f)}};
  const f32 U = (Q[0].u + Q[3].u) * 0.5f;
  const f32 V = (Q[0].v + Q[3].v) * 0.5f;
  if (SX == 0.0f || SY == 0.0f) return;
  for (s32 SIDE = 0; SIDE < 2; ++SIDE) {
    Rect2D S;
    for (s32 i = 0; i < 4; ++i) {
      S.V[i] = vertex((SPAN[SIDE][i & 1] - TX) / SX, ((i >> 1 ? 480.0f : 0.0f) - TY) / SY, U, V);
      S.C[i] = shaded(R->C[i], 0.0f, 1.0f);
    }
    draw_rect(&S, DEPTH);
  }
}

// true when the rect is upright and spans the whole 608 and the picture is wider
static s32 spans_picture(const Rect2D *R) {
  const f32 X0 = R->V[0].x;
  const f32 X1 = R->V[1].x;
  return X0 <= 0.0f && X1 >= 608.0f && PORT_2D_LEFT(X0) != X0 && R->V[2].x == X0 && R->V[3].x == X1 &&
         R->V[0].y == R->V[1].y && R->V[2].y == R->V[3].y;
}

// draws the primitives of a state, the one queued last first, and what a wide picture needs beside them
void Gfx2DDrawPrimitives(Gfx2DRec *DRAW, u8 ALPHA, s32 BRIGHTNESS) {
  for (; DRAW != NULL; DRAW = DRAW->next) {
    const Rgba8 COLOR = draw_color(DRAW->color.col, ALPHA, BRIGHTNESS);
    const Gfx2DVert *V = DRAW->quad.v;
    // after a 4:3 picture everything but the fades, untextured rects over the whole screen, is cut to its frame
    const s32 FADE_RECT = DRAW->type >= GFX2D_RECT && DRAW->type <= GFX2D_COLOR_QUAD && NODE_STATE != NULL &&
                          (NODE_STATE->FLAGS & GFX2D_SOURCE_MASK) == GFX2D_NO_TEXTURE && V[DRAW->type == GFX2D_RECT ? 1 : 3].y - V[0].y >= 400.0f;
    const s32 CUT = (FRAME_43 || FRAME_43_BEFORE) && !FADE_RECT && PORT_WIDE_FLAT_PICTURES();
    u32 OPEN[4];
    u32 SHUT[4];
    if (CUT) {
      const s32 MARGIN = (s32)PORT_2D_RIGHT(0.0f);
      GXGetScissor(&OPEN[0], &OPEN[1], &OPEN[2], &OPEN[3]);
      const s32 LEFT = (s32)OPEN[0] > MARGIN ? (s32)OPEN[0] : MARGIN;
      const s32 RIGHT = (s32)(OPEN[0] + OPEN[2]) < MARGIN + 608 ? (s32)(OPEN[0] + OPEN[2]) : MARGIN + 608;
      GXSetScissor(LEFT, OPEN[1], RIGHT > LEFT ? RIGHT - LEFT : 0, OPEN[3]);
      GXGetScissor(&SHUT[0], &SHUT[1], &SHUT[2], &SHUT[3]);
    }
    switch (DRAW->type) {
    case GFX2D_RECT:
    case GFX2D_QUAD:
    case GFX2D_COLOR_QUAD: {
      Rect2D R;
      if (DRAW->type == GFX2D_RECT) {
        R.V[0] = V[0];
        R.V[1] = vertex(V[1].x, V[0].y, V[1].u, V[0].v);
        R.V[2] = vertex(V[0].x, V[1].y, V[0].u, V[1].v);
        R.V[3] = V[1];
      } else {
        R.V[0] = V[0];
        R.V[1] = V[2];
        R.V[2] = V[3];
        R.V[3] = V[1];
      }
      R.C[0] = COLOR;
      for (s32 i = 1; i < 4; ++i) {
        R.C[i] = DRAW->type == GFX2D_COLOR_QUAD ? draw_color(DRAW->quad.corner[i - 1], ALPHA, BRIGHTNESS) : COLOR;
      }
      const s32 WIDE = spans_picture(&R);
      const s32 KIND = WIDE ? PORT_WIDE_PICTURE_KIND(NODE_STATE == NULL ? NULL : &NODE_STATE->a) : 0;
      // the menus' backdrop covers whatever picture was before it
      if (WIDE && PORT_WIDE_STRETCHED(KIND)) {
        FRAME_43 = FRAME_43_BEFORE = 0;
        if (CUT) GXSetScissor(OPEN[0], OPEN[1], OPEN[2], OPEN[3]);
      }
      if (PORT_WIDE_FLAT_PICTURES() && full_screen_size(&R) &&
          PORT_WIDE_PICTURE_KIND(NODE_STATE == NULL ? NULL : &NODE_STATE->a) == FEPOR_WIDE_FLAT) {
        if (CUT) GXSetScissor(OPEN[0], OPEN[1], OPEN[2], OPEN[3]);
        draw_rect(&R, DRAW->depth);
        draw_bars(&R, DRAW->depth);
        FRAME_43 = 1;
        PORT_WIDE_SIDES_DRAWN(FEPOR_WIDE_FLAT);
        break;
      }
      if (WIDE && PORT_WIDE_GRID(KIND)) {
        draw_rect(&R, DRAW->depth);
        draw_grid_sides(&R, DRAW->depth);
        PORT_WIDE_SIDES_DRAWN(KIND);
        PORT_WIDE_STRIP_DRAWN();
        break;
      }
      if (WIDE && PORT_WIDE_PANNING(KIND)) {
        draw_pan(&R, DRAW->depth);
        PORT_WIDE_SIDES_DRAWN(KIND);
        break;
      }
      if (WIDE && PORT_WIDE_STRETCHED(KIND)) {
        draw_stretched(&R, DRAW->depth);
        PORT_WIDE_SIDES_DRAWN(KIND);
        PORT_WIDE_STRIP_DRAWN();
        break;
      }
      // the scaled picture takes the queued rect's place, drawing both would double a fade
      if (WIDE && !PORT_WIDE_OWN_SIDES(KIND) && (talk_picture(&R) || (PORT_WIDE_ROOM(KIND) && room_picture(&R)))) {
        // a conversation's picture is cut at the top only
        draw_picture_fill(&R, DRAW->depth, PORT_WIDE_ROOM_STRIP(KIND), talk_picture(&R) ? 1.0f : PORT_WIDE_TOP_SHARE(KIND),
                          FILL_MAX_ZOOM);
        PORT_WIDE_SIDES_DRAWN(KIND);
        PORT_WIDE_STRIP_DRAWN();
        break;
      }
      if (WIDE && PORT_WIDE_STILL(KIND) && room_picture(&R)) {
        draw_picture_fill(&R, DRAW->depth, 0, PORT_WIDE_TOP_SHARE(KIND), STILL_MAX_ZOOM);
        PORT_WIDE_SIDES_DRAWN(KIND);
        PORT_WIDE_STRIP_DRAWN();
        break;
      }
      if (WIDE && PORT_WIDE_EDGED(KIND)) {
        draw_picture_fill(&R, DRAW->depth, 0, PORT_WIDE_EDGE_SHARE(&NODE_STATE->a), FILL_MAX_ZOOM);
        PORT_WIDE_SIDES_DRAWN(KIND);
        PORT_WIDE_STRIP_DRAWN();
        break;
      }
      if (PORT_WIDE_IS_TALK_BOX(PORT_WIDE_PICTURE_KIND(NODE_STATE == NULL ? NULL : &NODE_STATE->a))) {
        PORT_WIDE_TALK_BOX_DRAWN();
      }
      draw_rect(&R, DRAW->depth);
      // a 4:3 picture that paints no bars, such as a figure over the map, gets nothing beside it
      if (WIDE && KIND != FEPOR_WIDE_FLAT && KIND != FEPOR_WIDE_FLAT_OVER) {
        if (PORT_WIDE_OWN_SIDES(KIND)) {
          draw_still_sides(&R, DRAW->depth, PORT_WIDE_CUTOUT(KIND));
          PORT_WIDE_SIDES_DRAWN(KIND);
          PORT_WIDE_STRIP_DRAWN();
        } else {
          draw_strips(&R, DRAW->depth, PORT_WIDE_TILED(KIND));
        }
      } else if (banner_side(&R) != 0) {
        draw_banner_edge(&R, banner_side(&R), DRAW->depth);
        if (R.V[0].y + NODE_MTX[1][3] < 0.0f) PORT_WIDE_COUNT(FEPOR_WIDE_BANNER_ABOVE);
      }
      break;
    }
    case GFX2D_LINE:
      GXBegin(GX_LINES, GX_VTXFMT0, 2);
      draw_vertex(V[0], DRAW->depth, COLOR);
      draw_vertex(V[1], DRAW->depth, COLOR);
      GX_BATCH_END();
      break;
    case GFX2D_TEXT_PLAIN:
    case GFX2D_TEXT:
    case GFX2D_TEXT_TALK:
    case GFX2D_TEXT_BIG_KANA:
    case GFX2D_TEXT_DEBUG:
      draw_text(DRAW, COLOR, ALPHA, BRIGHTNESS);
      break;
    case GFX2D_TILES:
      Gfx2DDrawTiles(DRAW, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
      break;
    case GFX2D_CALL:
      if (DRAW->CALLBACK.FUNCTION != NULL) {
        DRAW->CALLBACK.FUNCTION(DRAW->CALLBACK.ARGUMENT);
      }
      break;
    }
    if (CUT) {
      // a queued callback may have set its own clip, which stays
      u32 NOW[4];
      GXGetScissor(&NOW[0], &NOW[1], &NOW[2], &NOW[3]);
      if (memcmp(NOW, SHUT, sizeof(NOW)) == 0) GXSetScissor(OPEN[0], OPEN[1], OPEN[2], OPEN[3]);
    }
  }
}
#endif

// what the drawing needs of a font file and of one of its letters
typedef struct {
  u8 pad0[8];
  u16 BASELINE;
  u8 padA[0xE];
  u16 FORMAT;
  u8 pad1A[4];
  u16 PAGE_WIDTH;
  u16 PAGE_HEIGHT;
} Font;
typedef struct {
  u8 pad0[8];
  u8 WIDTH;
  u8 HEIGHT;
  s8 LEFT;
  s8 TOP;
} Glyph;
Glyph *FontFindLetter(const u8 *TEXT);
const u8 *FontGetLetterAndWidth(const u8 *TEXT, void **PAGE, s32 *U, s32 *V, s32 *WIDTH, s32 *ADVANCE);

// draws a text letter by letter in the current font, each in the middle of its cell. control codes are drawn as letters
void TextDrawPlain(Rgba8 *__restrict TOP_COLOR, Rgba8 *__restrict BOTTOM_COLOR, char *TEXT, f32 X, f32 Y, f32 Z, f32 SCALE) {
  f32 TO_TEXTURE[3][4];
  TexObj PAGE;
  void *IMAGE;
  s32 PAGE_U;
  s32 PAGE_V;
  s32 LETTER_WIDTH;
  s32 LETTER_ADVANCE;
  s32 OLD_FONT;
  Font *FONT;
  Glyph *SHAPE;
  f32 U;
  f32 V;
  f32 ADVANCE;
  f32 SHAPE_WIDTH;
  f32 SHAPE_HEIGHT;
  f32 LEFT;
  f32 TOP;
  f32 WIDTH;

  PORT_TEXT_DRAWN(TEXT);
  OLD_FONT = FontSet(-1);
  FONT = FontGetFile();
  PSMTXScale(TO_TEXTURE, 1.0f / (f32)FONT->PAGE_WIDTH, 1.0f / (f32)FONT->PAGE_HEIGHT, 1.0f);
  GXLoadTexMtxImm(TO_TEXTURE, GX_TEXMTX0, GX_MTX2x4);
  while (*TEXT != 0) {
    SHAPE = FontFindLetter((const u8 *)TEXT);
    SHAPE_WIDTH = SHAPE->WIDTH;
    SHAPE_HEIGHT = SHAPE->HEIGHT;
    LEFT = SHAPE->LEFT * SCALE + X;
    TOP = -(SHAPE->TOP * SCALE - (FONT->BASELINE * SCALE + Y));
    TEXT = (char *)FontGetLetterAndWidth((const u8 *)TEXT, &IMAGE, &PAGE_U, &PAGE_V, &LETTER_WIDTH, &LETTER_ADVANCE);
    U = PAGE_U;
    V = PAGE_V;
    WIDTH = LETTER_WIDTH;
    ADVANCE = LETTER_ADVANCE;
    GXInitTexObj(&PAGE, IMAGE, FONT->PAGE_WIDTH, FONT->PAGE_HEIGHT, FONT->FORMAT, GX_CLAMP, GX_CLAMP, 0);
    GXLoadTexObj(&PAGE, GX_TEXMAP0);
    LEFT = SCALE * (0.5f * (ADVANCE - WIDTH)) + LEFT;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
      f32 W = SHAPE_WIDTH * SCALE;
      f32 H = SHAPE_HEIGHT * SCALE;
      GXPosition3f32(LEFT, TOP, Z);
      GXColor4u8(TOP_COLOR->r, TOP_COLOR->g, TOP_COLOR->b, TOP_COLOR->a);
      GXTexCoord2f32(U, V);
      GXPosition3f32(LEFT + W, TOP, Z);
      GXColor4u8(TOP_COLOR->r, TOP_COLOR->g, TOP_COLOR->b, TOP_COLOR->a);
      GXTexCoord2f32(U + SHAPE_WIDTH, V);
      GXPosition3f32(LEFT + W, TOP + H, Z);
      GXColor4u8(BOTTOM_COLOR->r, BOTTOM_COLOR->g, BOTTOM_COLOR->b, BOTTOM_COLOR->a);
      GXTexCoord2f32(U + SHAPE_WIDTH, V + SHAPE_HEIGHT);
      GXPosition3f32(LEFT, TOP + H, Z);
      GXColor4u8(BOTTOM_COLOR->r, BOTTOM_COLOR->g, BOTTOM_COLOR->b, BOTTOM_COLOR->a);
      GXTexCoord2f32(U, V + SHAPE_HEIGHT);
      GX_BATCH_END();
    }
    X += ADVANCE * SCALE;
  }
  FontSet(OLD_FONT);
}

// empties the queue for the next frame. the state being set starts at the upper left corner without a texture
void Gfx2DClearQueue(void) {
#ifdef __MWERKS__
  Gfx2DQueue->cur = Gfx2DQueue->base + 0xAC;
#else
  Gfx2DQueue->cur = Gfx2DQueue->base + sizeof(Gfx2D);
  memset(&Gfx2DQueue->st, 0, sizeof(Gfx2DQueue->st));
#endif
  Gfx2DQueue->head = 0;
  Gfx2DQueue->PRIMITIVES = 0;
  Gfx2DQueue->nodes = 0;
  PSMTXIdentity(Gfx2DQueue->st.MATRIX);
  Gfx2DQueue->st.CALL = 0;
  Gfx2DQueue->st.CALL_ARGUMENT = 0;
  Gfx2DQueue->st.ALPHA = 0xFF;
  Gfx2DQueue->st.BRIGHTNESS = 0x80;
  Gfx2DQueue->st.FLAGS = 0;
  Gfx2DQueue->PHASE = GFX2D_EMPTY;
}

// the matrix slots of the graphics processor that the queue uses
#define MATRIX_SLOTS 10
PORT_SECTION(".data") s16 Gfx2DMatrixSlots[MATRIX_SLOTS] = {0, 3, 6, 9, 12, 15, 18, 21, 24, 27};

typedef f32 Matrix44[4][4];

// the projection and vertex format of every primitive but the calls: position, colour and texture coordinates
static inline void set_projection(void) {
  Matrix44 PROJECTION;
  C_MTXOrtho(PROJECTION, 0.0f, SCREEN_HEIGHT, PORT_2D_LEFT(0.0f), PORT_2D_RIGHT(SCREEN_WIDTH), 0.0f, -1000.0f);
  GXSetProjection(PROJECTION, GX_ORTHOGRAPHIC);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTevStages(1);
}

// opaque states write the depth buffer and are cut out at half alpha
static inline void set_opaque(void) {
  GXCacheZMode(1, GX_LEQUAL, 1);
  GXCacheZCompLoc(0);
  GXCacheAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
}

static inline void set_blended(void) {
  GXCacheZMode(1, GX_LEQUAL, 0);
  GXCacheZCompLoc(1);
  GXCacheAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
}

// puts the matrices of the next nodes into the graphics processor, up to one that may overwrite them
static inline void load_matrices(Gfx2DNode **NODES) {
  s32 i;
  for (i = 0; *NODES != NULL && i < MATRIX_SLOTS; NODES++, i++) {
    if ((*NODES)->st.FLAGS & GFX2D_OWN_DRAWING) {
      (*NODES)->MATRIX_SLOT = Gfx2DMatrixSlots[i];
      GXLoadPosMtxImm((*NODES)->st.MATRIX, Gfx2DMatrixSlots[i]);
      break;
    }
    (*NODES)->MATRIX_SLOT = Gfx2DMatrixSlots[i];
    GXLoadPosMtxImm((*NODES)->st.MATRIX, Gfx2DMatrixSlots[i]);
  }
}

static inline void run_call(Gfx2DNode *NODE) {
#ifdef __MWERKS__
  NODE->st.CALL(NODE->st.FLAGS, NODE->st.CALL_ARGUMENT, &NODE->st.a, &NODE->st.PALETTE, NODE->st.PALETTE_SLOT);
#else
  if (NODE->st.CALL != NULL) {
    NODE->st.CALL(NODE->st.CALL_ARGUMENT);
  }
#endif
}

// all nodes in the order they are drawn: opaque ones, blended ones behind the 3d scene, then the rest from back to front
static inline Gfx2DNode **sorted_nodes(void) {
#ifdef __MWERKS__
  u8 HAS_CHANGED = 1;
#endif
  Gfx2DNode **LIST = (Gfx2DNode **)take_space((Gfx2DQueue->nodes + 1) * sizeof(Gfx2DNode *));
  Gfx2DNode **END;
  Gfx2DNode *NODE;
  s32 i;

  END = LIST;
  for (NODE = Gfx2DQueue->head; NODE != NULL; NODE = NODE->next) {
    *END++ = NODE;
    if (!(NODE->st.FLAGS & GFX2D_BLEND_MASK)) {
      if (NODE->st.FLAGS & GFX2D_BEHIND) {
        NODE->st.DEPTH = 2000.0f;
      } else {
        NODE->st.DEPTH = 2001.0f;
      }
    } else if (NODE->st.FLAGS & GFX2D_BEHIND) {
      NODE->st.DEPTH += 1000.0f;
    }
  }
#ifdef __MWERKS__
  while (HAS_CHANGED) {
    HAS_CHANGED = 0;
    for (i = 0; i < Gfx2DQueue->nodes - 1; i++) {
      if (LIST[i]->st.DEPTH < LIST[i + 1]->st.DEPTH) {
        NODE = LIST[i];
        LIST[i] = LIST[i + 1];
        LIST[i + 1] = NODE;
        HAS_CHANGED = 1;
      }
    }
  }
#else
  for (i = 1; i < END - LIST; i++) {
    s32 AT = i;
    for (NODE = LIST[i]; AT > 0 && LIST[AT - 1]->st.DEPTH < NODE->st.DEPTH; AT--) {
      LIST[AT] = LIST[AT - 1];
    }
    LIST[AT] = NODE;
  }
#endif
  LIST[Gfx2DQueue->nodes] = NULL;
  return LIST;
}

// a call may have set a clip rect of its own
#define RESET_CLIP() \
  GXGetScissor(&NOW_LEFT, &NOW_TOP, &NOW_WIDTH, &NOW_HEIGHT); \
  if (CLIP_LEFT != NOW_LEFT || CLIP_TOP != NOW_TOP || CLIP_WIDTH != NOW_WIDTH || CLIP_HEIGHT != NOW_HEIGHT) { \
    GXSetScissor(CLIP_LEFT, CLIP_TOP, CLIP_WIDTH, CLIP_HEIGHT); \
  }

static inline void draw_node(Gfx2DNode **NODE) {
  if ((*NODE)->st.FLAGS & GFX2D_CALL_AS_STATE) {
    run_call(*NODE);
  } else {
    Gfx2DLoadState((*NODE)->st.FLAGS, &(*NODE)->st.a, &(*NODE)->st.PALETTE, (*NODE)->st.PALETTE_SLOT);
  }
  if ((*NODE)->MATRIX_SLOT < 0) {
    load_matrices(NODE);
  }
  GXCacheCurrentMtx((*NODE)->MATRIX_SLOT);
#ifndef __MWERKS__
  NODE_MTX = (const f32 (*)[4])(*NODE)->st.MATRIX;
  NODE_STATE = ((*NODE)->st.FLAGS & GFX2D_CALL_AS_STATE) ? NULL : &(*NODE)->st;
#endif
  if ((*NODE)->st.FLAGS & GFX2D_CALL_BEFORE) {
    run_call(*NODE);
  }
  if (Gfx2DQueue->FADE == 0xFF || ((*NODE)->st.FLAGS & GFX2D_OWN_DRAWING)) {
    Gfx2DDrawPrimitives((*NODE)->rec, (*NODE)->st.ALPHA, (*NODE)->st.BRIGHTNESS);
  } else if (Gfx2DQueue->FADE != 0) {
    Gfx2DDrawPrimitives((*NODE)->rec, (Gfx2DQueue->FADE * (*NODE)->st.ALPHA) >> 8, (*NODE)->st.BRIGHTNESS);
  }
  if ((*NODE)->st.FLAGS & GFX2D_CALL_AFTER) {
    run_call(*NODE);
  }
  if ((*NODE)->st.FLAGS & GFX2D_OWN_DRAWING) {
    if (!((*NODE)->st.FLAGS & GFX2D_BLEND_MASK)) {
      set_opaque();
    } else {
      set_blended();
    }
    set_projection();
  }
}

// draws the queue. the clip rect is the one that is set now
void Gfx2DDrawQueue(void) {
  u32 CLIP_LEFT, CLIP_TOP, CLIP_WIDTH, CLIP_HEIGHT;
  u32 NOW_LEFT, NOW_TOP, NOW_WIDTH, NOW_HEIGHT;
  Gfx2DNode **NODE;

  Gfx2DQueue->TICKS = OSGetTick();
  set_projection();
  NODE = sorted_nodes();
  GXGetScissor(&CLIP_LEFT, &CLIP_TOP, &CLIP_WIDTH, &CLIP_HEIGHT);
  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(SCREEN_WIDTH), SCREEN_HEIGHT, Gfx2DQueue->FRONT_NEAR, Gfx2DQueue->FRONT_FAR);
  set_opaque();
  for (; *NODE != NULL; NODE++) {
    if ((*NODE)->st.FLAGS & GFX2D_BLEND_MASK) goto BLENDED;
    if ((*NODE)->st.FLAGS & GFX2D_BEHIND) break;
    RESET_CLIP();
    draw_node(NODE);
  }
  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(SCREEN_WIDTH), SCREEN_HEIGHT, Gfx2DQueue->BEHIND_NEAR, Gfx2DQueue->BEHIND_FAR);
  for (; *NODE != NULL; NODE++) {
    if ((*NODE)->st.FLAGS & GFX2D_BLEND_MASK) break;
    RESET_CLIP();
    draw_node(NODE);
  }
BLENDED:
  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(SCREEN_WIDTH), SCREEN_HEIGHT, Gfx2DQueue->BEHIND_NEAR, Gfx2DQueue->BEHIND_FAR);
  set_blended();
  for (; *NODE != NULL; NODE++) {
    if (!((*NODE)->st.FLAGS & GFX2D_BEHIND)) break;
    RESET_CLIP();
    draw_node(NODE);
  }
  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(SCREEN_WIDTH), SCREEN_HEIGHT, Gfx2DQueue->FRONT_NEAR, Gfx2DQueue->FRONT_FAR);
  for (; *NODE != NULL; NODE++) {
    RESET_CLIP();
    draw_node(NODE);
  }
  Gfx2DQueue->TICKS = OSGetTick() - Gfx2DQueue->TICKS;
  Gfx2DQueue->FADE = 0xFF;
#ifndef __MWERKS__
  FRAME_43_BEFORE = FRAME_43;
  FRAME_43 = 0;
  PORT_WIDE_PICTURES_DONE();
#endif
}

// moves the node with the state just set to the front of the list, NULL when there is none yet
static inline Gfx2DNode *find_node(void) {
  Gfx2D *QUEUE;
  Gfx2DNode *NODE;
  Gfx2DNode *PREVIOUS;

  Gfx2DQueue->hash = DrawStateSum(&Gfx2DQueue->st);
  PREVIOUS = NULL;
  QUEUE = Gfx2DQueue;
  for (NODE = QUEUE->head; NODE != NULL; PREVIOUS = NODE, NODE = NODE->next) {
    if (NODE->hash == QUEUE->hash && COMPARE_STATES(&NODE->st, &QUEUE->st) == 0) {
      if (Gfx2DQueue->head == NODE) {
        return NODE;
      }
      if (PREVIOUS != NULL) {
        PREVIOUS->next = NODE->next;
      }
      NODE->next = Gfx2DQueue->head;
      Gfx2DQueue->head = NODE;
      return NODE;
    }
  }
  return NULL;
}

static inline void init_text(void) {
  Gfx2DRec *DRAW = newest();
  u8 *COLOR;
  DRAW->text.SCALE = 1.0f;
  DRAW->text.SLANT = 0.0f;
  DRAW->text.SHADOW = 0;
  DRAW->text.OUTLINE = 0;
  COLOR = (u8 *)TextColorGet(1);
  DRAW->text.TOP_COLOR[0] = COLOR[0];
  DRAW->text.TOP_COLOR[1] = COLOR[1];
  DRAW->text.TOP_COLOR[2] = COLOR[2];
  DRAW->text.TOP_COLOR[3] = COLOR[3];
}

// adds a white primitive (GFX2D_RECT and so on) to the state set last
void Gfx2DBeginDraw(u8 KIND) {
  Gfx2DRec *DRAW;
  s32 SIZE;

  if (Gfx2DQueue->PHASE == GFX2D_STATE_READY) {
    if (find_node() == NULL) {
      Gfx2DNode *NODE = (Gfx2DNode *)take_space(sizeof(Gfx2DNode));
      NODE->next = Gfx2DQueue->head;
      Gfx2DQueue->head = NODE;
      NODE->rec = NULL;
      NODE->MATRIX_SLOT = -1;
      NODE->hash = Gfx2DQueue->hash;
      COPY_STATE(&NODE->st, &Gfx2DQueue->st);
      Gfx2DQueue->nodes++;
    }
    Gfx2DQueue->PHASE = GFX2D_ADDING;
  }
#ifdef __MWERKS__
  switch (KIND) {
  case GFX2D_RECT:
  case GFX2D_LINE:
    SIZE = 0x30;
    break;
  case GFX2D_QUAD:
    SIZE = 0x50;
    break;
  case GFX2D_COLOR_QUAD:
    SIZE = 0x5C;
    break;
  case GFX2D_TEXT_PLAIN:
  case GFX2D_TEXT:
  case GFX2D_TEXT_TALK:
  case GFX2D_TEXT_DEBUG:
    SIZE = 0x28;
    break;
  case GFX2D_TILES:
    SIZE = 0x38;
    break;
  case GFX2D_CALL:
    SIZE = 0x18;
    break;
  default:
    // Prim2D.c, "an undefined primitive"
    OSPanic(lbl_802709E8 + 0x1A, 0x54B, lbl_802709E8 + 0x23);
    break;
  }
#else
  SIZE = sizeof(Gfx2DRec);
#endif
  DRAW = (Gfx2DRec *)take_space(SIZE);
#ifndef __MWERKS__
  memset(DRAW, 0, SIZE);
#endif
  DRAW->type = KIND;
  DRAW->size = SIZE;
  DRAW->depth = 0.0f;
  DRAW->color.word = -1;
  DRAW->next = Gfx2DQueue->head->rec;
  Gfx2DQueue->head->rec = DRAW;
  switch (KIND) {
  case GFX2D_TEXT_PLAIN:
  case GFX2D_TEXT:
  case GFX2D_TEXT_TALK:
  case GFX2D_TEXT_DEBUG:
    init_text();
    break;
  }
}

void Gfx2DEndDraw(void) {
  Gfx2DQueue->PRIMITIVES = Gfx2DQueue->PRIMITIVES + 1;
}

void Gfx2DSetDrawDepth(f32 DEPTH) {
  newest()->depth = DEPTH;
}

void Gfx2DSetTextPosition(f32 X, f32 Y) {
  Gfx2DRec *DRAW = newest();

  DRAW->text.x = X;
  DRAW->text.y = Y;
}

// the upper left corner
void Gfx2DSetCorner1(f32 X, f32 Y, f32 U, f32 V) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[0].x = X;
  DRAW->quad.v[0].y = Y;
  DRAW->quad.v[0].u = U;
  DRAW->quad.v[0].v = V;
}

// the lower right corner
void Gfx2DSetCorner2(f32 X, f32 Y, f32 U, f32 V) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[1].x = X;
  DRAW->quad.v[1].y = Y;
  DRAW->quad.v[1].u = U;
  DRAW->quad.v[1].v = V;
}

// a rect with the whole picture
void Gfx2DSetRect(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  Gfx2DRec *DRAW = newest();
  DRAW->quad.v[0].x = X;
  DRAW->quad.v[1].x = X + WIDTH;
  DRAW->quad.v[0].y = Y;
  DRAW->quad.v[1].y = Y + HEIGHT;
  DRAW->quad.v[0].v = 0.0f;
  DRAW->quad.v[0].u = 0.0f;
  DRAW->quad.v[1].v = 1.0f;
  DRAW->quad.v[1].u = 1.0f;
}

// the part of the picture by its size
void Gfx2DSetPicturePart(f32 U, f32 V, f32 WIDTH, f32 HEIGHT) {
  Gfx2DRec *DRAW = newest();
  DRAW->quad.v[0].u = U;
  DRAW->quad.v[0].v = V;
  DRAW->quad.v[1].u = U + WIDTH;
  DRAW->quad.v[1].v = V + HEIGHT;
}

// the rect by its corners, the part of the picture stays
void Gfx2DSetCorners(f32 LEFT, f32 TOP, f32 RIGHT, f32 BOTTOM) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[0].x = LEFT;
  DRAW->quad.v[0].y = TOP;
  DRAW->quad.v[1].x = RIGHT;
  DRAW->quad.v[1].y = BOTTOM;
}

void Gfx2DSetPictureRect(f32 LEFT, f32 TOP, f32 RIGHT, f32 BOTTOM) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[0].u = LEFT;
  DRAW->quad.v[0].v = TOP;
  DRAW->quad.v[1].u = RIGHT;
  DRAW->quad.v[1].v = BOTTOM;
}

// a part of a picture at X and Y in its own size
void Gfx2DSetPiece(f32 X, f32 Y, f32 U, f32 V, f32 WIDTH, f32 HEIGHT) {
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetPicturePart(U, V, WIDTH, HEIGHT);
}

void Gfx2DFlipPictureX(void) {
  f32 U;
  Gfx2DRec *DRAW = newest();

  U = DRAW->quad.v[0].u;
  DRAW->quad.v[0].u = DRAW->quad.v[1].u;
  DRAW->quad.v[1].u = U;
}

void Gfx2DFlipPictureY(void) {
  f32 V;
  Gfx2DRec *DRAW = newest();

  V = DRAW->quad.v[0].v;
  DRAW->quad.v[0].v = DRAW->quad.v[1].v;
  DRAW->quad.v[1].v = V;
}

void Gfx2DSetColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  Gfx2DRec *DRAW = newest();
  set_color(DRAW->color.col, RED, GREEN, BLUE, ALPHA);
}

void Gfx2DSetDrawAlpha(u8 ALPHA) {
  newest()->color.col[3] = ALPHA;
}

void Gfx2DSetGXColor(GXColor COLOR) {
  Gfx2DRec *DRAW = newest();
  set_color(DRAW->color.col, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
}

// the upper right corner
void Gfx2DSetCorner3(f32 X, f32 Y, f32 U, f32 V) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[2].x = X;
  DRAW->quad.v[2].y = Y;
  DRAW->quad.v[2].u = U;
  DRAW->quad.v[2].v = V;
}

// the lower left corner
void Gfx2DSetCorner4(f32 X, f32 Y, f32 U, f32 V) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[3].x = X;
  DRAW->quad.v[3].y = Y;
  DRAW->quad.v[3].u = U;
  DRAW->quad.v[3].v = V;
}

// makes an upright quad out of the first two corners
void Gfx2DSetOtherCorners(void) {
  Gfx2DRec *DRAW = newest();

  DRAW->quad.v[2].x = DRAW->quad.v[1].x;
  DRAW->quad.v[2].y = DRAW->quad.v[0].y;
  DRAW->quad.v[3].x = DRAW->quad.v[0].x;
  DRAW->quad.v[3].y = DRAW->quad.v[1].y;
  DRAW->quad.v[2].u = DRAW->quad.v[1].u;
  DRAW->quad.v[2].v = DRAW->quad.v[0].v;
  DRAW->quad.v[3].u = DRAW->quad.v[0].u;
  DRAW->quad.v[3].v = DRAW->quad.v[1].v;
}

// turns the picture in a quad by 90 degrees to the left
void Gfx2DTurnPictureLeft(void) {
  f32 U;
  f32 V;
  Gfx2DRec *DRAW = newest();

  U = DRAW->quad.v[0].u;
  V = DRAW->quad.v[0].v;
  DRAW->quad.v[0].u = DRAW->quad.v[2].u;
  DRAW->quad.v[0].v = DRAW->quad.v[2].v;
  DRAW->quad.v[2].u = DRAW->quad.v[1].u;
  DRAW->quad.v[2].v = DRAW->quad.v[1].v;
  DRAW->quad.v[1].u = DRAW->quad.v[3].u;
  DRAW->quad.v[1].v = DRAW->quad.v[3].v;
  DRAW->quad.v[3].u = U;
  DRAW->quad.v[3].v = V;
}

// and to the right
void Gfx2DTurnPicture(void) {
  f32 U;
  f32 V;
  Gfx2DRec *DRAW = newest();

  U = DRAW->quad.v[0].u;
  V = DRAW->quad.v[0].v;
  DRAW->quad.v[0].u = DRAW->quad.v[3].u;
  DRAW->quad.v[0].v = DRAW->quad.v[3].v;
  DRAW->quad.v[3].u = DRAW->quad.v[1].u;
  DRAW->quad.v[3].v = DRAW->quad.v[1].v;
  DRAW->quad.v[1].u = DRAW->quad.v[2].u;
  DRAW->quad.v[1].v = DRAW->quad.v[2].v;
  DRAW->quad.v[2].u = U;
  DRAW->quad.v[2].v = V;
}

static inline void move_corner(Mtx MATRIX, f32 *CORNER) {
  f32 Y = CORNER[1];
  f32 X = CORNER[0];
  CORNER[0] = MATRIX[0][3] + (MATRIX[0][0] * X + MATRIX[0][1] * Y);
  CORNER[1] = MATRIX[1][3] + (MATRIX[1][0] * X + MATRIX[1][1] * Y);
}

// turns the four corners of a quad around a point, in degrees
void Gfx2DRotate(f32 CENTER_X, f32 CENTER_Y, f32 ANGLE) {
  Mtx MOVE;
  Mtx TURN;
  Gfx2DRec *DRAW = newest();

  PSMTXTrans(MOVE, -CENTER_X, -CENTER_Y, 0.0f);
  PSMTXRotRad(TURN, 'Z', DEGREE * ANGLE);
  PSMTXConcat(TURN, MOVE, TURN);
  PSMTXTrans(MOVE, CENTER_X, CENTER_Y, 0.0f);
  PSMTXConcat(MOVE, TURN, TURN);
  move_corner(TURN, &DRAW->quad.v[0].x);
  move_corner(TURN, &DRAW->quad.v[2].x);
  move_corner(TURN, &DRAW->quad.v[3].x);
  move_corner(TURN, &DRAW->quad.v[1].x);
}

// where in the picture GFX2D_TILES start, in pixels
void Gfx2DSetTileStart(f32 X, f32 Y) {
  Gfx2DRec *DRAW = newest();
  DRAW->quad.v[2].x = X;
  DRAW->quad.v[2].y = Y;
}

// what a GFX2D_CALL runs
#ifdef __MWERKS__
void Gfx2DSetCall(sptr CALL, void *ARGUMENT) {
  Gfx2DRec *DRAW = newest();
  DRAW->w[0] = CALL;
  DRAW->w[1] = (s32)ARGUMENT;
}
#else
void port_gfx2d_draw_action(Gfx2DAction ACTION, void *ARGUMENT) {
  port_gfx2d_note_argument(ARGUMENT);
  Gfx2DRec *R = Gfx2DQueue->head->rec;
  R->CALLBACK.FUNCTION = ACTION;
  R->CALLBACK.ARGUMENT = ARGUMENT;
}
#endif

// the corners of a GFX2D_COLOR_QUAD
void Gfx2DSetCornerColors(GXColor TOP_LEFT, GXColor TOP_RIGHT, GXColor BOTTOM_LEFT, GXColor BOTTOM_RIGHT) {
  Gfx2DRec *DRAW = newest();
  COPY_COLOR(DRAW->color.col, TOP_LEFT);
  COPY_COLOR(DRAW->quad.corner[0], TOP_RIGHT);
  COPY_COLOR(DRAW->quad.corner[1], BOTTOM_LEFT);
  COPY_COLOR(DRAW->quad.corner[2], BOTTOM_RIGHT);
}

// the colour at the top of a text, after Gfx2DSetText
void Gfx2DSetTopColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  Gfx2DRec *DRAW = newest();
  set_color(DRAW->text.TOP_COLOR, RED, GREEN, BLUE, ALPHA);
}

void Gfx2DSetScale(f32 SCALE) {
  newest()->text.SCALE = SCALE;
}

void Gfx2DSetSlant(f32 SLANT) {
  newest()->text.SLANT = SLANT;
}

// how far a text's shadow is from it in pixels
void Gfx2DSetShadow(u8 IS_ON, f32 WIDTH) {
  s16 FIXED = (s16)(256.0f * WIDTH);
  Gfx2DRec *DRAW = newest();
  DRAW->text.SHADOW = (IS_ON == 0) ? 0 : FIXED;
}

// the width of a text's outline in pixels
void Gfx2DSetOutline(u8 IS_ON, f32 WIDTH) {
  s16 FIXED = (s16)(256.0f * WIDTH);
  Gfx2DRec *DRAW = newest();
  DRAW->text.OUTLINE = (IS_ON == 0) ? 0 : FIXED;
}

// copies the text into the queue. it has one colour from top to bottom until Gfx2DSetTopColor changes that. the original counts at
// most 0xD4 bytes and still copies all of a longer one
void Gfx2DSetText(const char *TEXT) {
#ifdef __MWERKS__
  u32 LENGTH = 1;
  char *TO;
  Gfx2D *QUEUE = Gfx2DQueue;
  Gfx2DRec *DRAW = QUEUE->head->rec;

  if (TEXT == NULL) {
    TEXT = lbl_80375044;
  }
  while (*TEXT++ != 0) {
    LENGTH++;
  }
  TEXT -= LENGTH;
  LENGTH = (LENGTH + 3) & 0xFC;
  if (LENGTH > 0xD4) {
    LENGTH = 0xD4;
  }
  TO = (char *)take_space(LENGTH);
  while (*TEXT != 0) {
    *TO++ = *TEXT++;
  }
  *TO = 0;
  DRAW->size += (u8)LENGTH;
  DRAW->text.TOP_COLOR[0] = DRAW->color.col[0];
  DRAW->text.TOP_COLOR[1] = DRAW->color.col[1];
  DRAW->text.TOP_COLOR[2] = DRAW->color.col[2];
  DRAW->text.TOP_COLOR[3] = DRAW->color.col[3];
#else
  Gfx2DRec *DRAW = newest();
  u32 LENGTH = 0;
  u32 SIZE;
  if (TEXT != NULL) {
    while (LENGTH < 0xD3 && TEXT[LENGTH] != '\0') {
      ++LENGTH;
    }
  }
  SIZE = (LENGTH + 4) & ~3U;
  DRAW->text.STRING = (char *)take_space(SIZE);
  if (LENGTH != 0) {
    memcpy(DRAW->text.STRING, TEXT, LENGTH);
  }
  DRAW->text.STRING[LENGTH] = '\0';
  DRAW->size += SIZE;
  memcpy(DRAW->text.TOP_COLOR, DRAW->color.col, sizeof(DRAW->text.TOP_COLOR));
#endif
}

// how long the last flush took and what the queue holds, for the debug display. any of them can be NULL
void Gfx2DGetCounts(s32 *TICKS, s16 *PRIMITIVES, s16 *STATES, s32 *BYTES) {
  if (TICKS != NULL) {
    *TICKS = Gfx2DQueue->TICKS;
  }
  if (PRIMITIVES != NULL) {
    *PRIMITIVES = Gfx2DQueue->PRIMITIVES;
  }
  if (STATES != NULL) {
    *STATES = Gfx2DQueue->nodes;
  }
  if (BYTES != NULL) {
    *BYTES = (sptr)Gfx2DQueue->cur - (sptr)Gfx2DQueue->base;
  }
}

// fills the rect of GFX2D_TILES with the part of the picture from (v[0].u, v[0].v) to (v[1].u, v[1].v), again and again. the
// first column and row start inside of it
void Gfx2DDrawTiles(Gfx2DRec *DRAW, s32 RED, s32 GREEN, s32 BLUE, s32 ALPHA) {
  u8 r = RED;
  u8 g = GREEN;
  u8 b = BLUE;
  u8 a = ALPHA;
  f32 Y0;
  f32 Y1;
  f32 V0;
  f32 U1;
  f32 V1;
  f32 X0;
  f32 X1;
  f32 U0;

  V1 = DRAW->quad.v[1].v;
  Y0 = DRAW->quad.v[0].y;
  Y1 = Y0 + (DRAW->quad.v[1].v - DRAW->quad.v[0].v) - DRAW->quad.v[2].y;
  V0 = DRAW->quad.v[0].v + DRAW->quad.v[2].y;
  for (;;) {
    if (Y1 > DRAW->quad.v[1].y) {
      V1 -= Y1 - DRAW->quad.v[1].y;
      Y1 = DRAW->quad.v[1].y;
    }
    U1 = DRAW->quad.v[1].u;
    X0 = DRAW->quad.v[0].x;
    X1 = X0 + (DRAW->quad.v[1].u - DRAW->quad.v[0].u) - DRAW->quad.v[2].x;
    U0 = DRAW->quad.v[0].u + DRAW->quad.v[2].x;
    for (;;) {
      if (X1 > DRAW->quad.v[1].x) {
        U1 -= X1 - DRAW->quad.v[1].x;
        X1 = DRAW->quad.v[1].x;
      }
      GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
      GXPosition3f32(X0, Y0, DRAW->depth);
      GXColor4u8(r, g, b, a);
      GXTexCoord2f32(U0, V0);
      GXPosition3f32(X1, Y0, DRAW->depth);
      GXColor4u8(r, g, b, a);
      GXTexCoord2f32(U1, V0);
      GXPosition3f32(X0, Y1, DRAW->depth);
      GXColor4u8(r, g, b, a);
      GXTexCoord2f32(U0, V1);
      GXPosition3f32(X1, Y1, DRAW->depth);
      GXColor4u8(r, g, b, a);
      GXTexCoord2f32(U1, V1);
      GX_BATCH_END();
      if (X1 >= DRAW->quad.v[1].x) {
        break;
      }
      X0 = X1;
      U0 = DRAW->quad.v[0].u;
      X1 += DRAW->quad.v[1].u - DRAW->quad.v[0].u;
    }
    if (Y1 >= DRAW->quad.v[1].y) {
      break;
    }
    Y0 = Y1;
    V0 = DRAW->quad.v[0].v;
    Y1 += DRAW->quad.v[1].v - DRAW->quad.v[0].v;
  }
}

static inline s32 aligned_left(s32 X, s32 ALIGN, char *TEXT) {
  s32 LEFT = X;
  s32 WIDTH = TextWidth(TEXT, -1, newest()->text.SCALE);
  switch (ALIGN) {
  case GFX2D_ALIGN_LEFT:
    break;
  case GFX2D_ALIGN_RIGHT:
    LEFT = X - WIDTH;
    break;
  case GFX2D_ALIGN_CENTER:
    LEFT = X - WIDTH / 2;
    break;
  }
  return LEFT;
}

// the text of a number. WITH_SIGN puts a plus or minus in front, without it a negative number is "--"
void Gfx2DSetNumber(s32 X, s32 Y, s32 ALIGN, u8 WITH_SIGN, s32 VALUE) {
  char TEXT[16];
  char *DIGITS;
  char *TO;
  s32 i;
  s32 FIRST = 0;
  s32 COUNT = 0;
  char DIGIT;

  if (WITH_SIGN) {
    if (VALUE < 0) {
      VALUE *= -1;
      TEXT[0] = '-';
    } else {
      TEXT[0] = '+';
    }
    FIRST = 1;
  } else if (VALUE < 0) {
    TEXT[0] = '-';
    TEXT[1] = '-';
    TEXT[2] = 0;
    goto ADD;
  }
  DIGITS = TEXT + FIRST + COUNT;
  TO = DIGITS;
  // the last digit comes first, so they are turned round after it
  do {
    COUNT++;
    *TO++ = VALUE % 10 + '0';
    VALUE /= 10;
  } while (VALUE != 0);
  for (i = 0; i < (COUNT >> 1); i++) {
    DIGIT = TEXT[FIRST + i];
    TEXT[FIRST + i] = TEXT[FIRST + COUNT - 1 - i];
    TEXT[FIRST + COUNT - 1 - i] = DIGIT;
  }
  DIGITS[COUNT] = 0;
ADD:
  Gfx2DSetTextPosition(aligned_left(X, ALIGN, TEXT), Y);
  Gfx2DSetText(TEXT);
}
