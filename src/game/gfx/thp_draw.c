#include "m2c/m2c_prelude.h"
#include <dolphin/gx/GXEnum.h>
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_draw.h"
#include "game/proto/gx_cache.h"
#pragma force_active off

// how a movie picture gets on the screen, from the player in the sdk (THPDraw.c)

#ifdef PORT_GAME_SDK
typedef struct { u32 d[8]; } GXTexObj;
typedef struct GXColorS10 { s16 r, g, b, a; } GXColorS10;

void C_MTXOrtho(Mtx44 M, f32 TOP, f32 BOTTOM, f32 LEFT, f32 RIGHT, f32 NEAR_Z, f32 FAR_Z);
void GXBegin(s32 SHAPE, s32 FORMAT, u16 COUNT);
void GXClearVtxDesc(void);
void GXInitTexObj(GXTexObj *TEXTURE, void *IMAGE, u16 WIDTH, u16 HEIGHT, s32 FORMAT, s32 WRAP_S, s32 WRAP_T, u8 HAS_MIPMAP);
void GXInitTexObjLOD(GXTexObj *TEXTURE, s32 MIN, s32 MAG, f32 MIN_LOD, f32 MAX_LOD, f32 BIAS, u8 CLAMPS_BIAS, u8 IS_EDGE_LOD, s32 ANISOTROPY);
void GXLoadPosMtxImm(Mtx M, u32 ID);
void GXLoadTexObj(GXTexObj *TEXTURE, s32 MAP);
void GXSetDispCopyGamma(s32 GAMMA);
void GXSetProjection(Mtx44 M, s32 TYPE);
void GXSetScissor(u32 LEFT, u32 TOP, u32 WIDTH, u32 HEIGHT);
void GXSetTevColorS10(s32 ID, GXColorS10 COLOR);
void GXSetTevKAlphaSel(s32 STAGE, s32 SELECTION);
void GXSetTevKColor(s32 ID, GXColor COLOR);
void GXSetTevKColorSel(s32 STAGE, s32 SELECTION);
void GXSetTevSwapModeTable(s32 TABLE, s32 R, s32 G, s32 B, s32 A);
void GXSetViewport(f32 LEFT, f32 TOP, f32 WIDTH, f32 HEIGHT, f32 NEAR_Z, f32 FAR_Z);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, u8 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
void PSMTXIdentity(Mtx M);
#endif
void GXInvalidateTexAll(void);

// what turns the planes into red, green and blue. green is in the alpha of each
static const GXColorS10 OFFSET = {-0x5A, 0, -0x72, 0x87};
static const GXColor FROM_U = {0, 0, 0xE2, 0x58};
static const GXColor FROM_V = {0xB3, 0, 0, 0xB6};
static const GXColor RED_AND_BLUE = {0xFF, 0, 0xFF, 0x80};

#ifdef PORT_AURORA
#ifdef FEPOR_RUNTIME
u8 port_chapter_movie(void);
#endif

// graphics.widescreen: the chapter card movie fills the whole width in its own shape and is cut at the top and bottom,
// so the medallion runs out at the edge of the screen as it does at 4:3. the title plate is drawn on top by its own
// process and stays where it is. the live action opening movie keeps its bars
static s32 card_margin(s16 X) {
#ifdef FEPOR_RUNTIME
  return X == 0 && port_chapter_movie() && !PORT_WIDE_FLAT_PICTURES() ? PORT_2D_X_INT(0) : 0;
#else
  return 0;
#endif
}

// the orb of movie/chapter.thp as shares of its height: its centre keeps its height on the screen while the orb fits, and
// the cut moves down when it would not
#define CARD_ORB_CENTRE (320.0f / 448.0f)
#define CARD_ORB_BOTTOM (410.0f / 448.0f)
#define CARD_TEX_ONE 32768.0f

static void draw_card_wide(GXTexObj *T0, GXTexObj *T1, GXTexObj *T2, s32 PAD, s16 Y, s16 W, s16 H, s16 DW, s16 DH) {
  Mtx44 PROJECTION;
  GXTexObj *PLANES[3] = {T0, T1, T2};
  // the movie is sampled unfiltered, which shows as blocks once it is scaled up
  for (s32 i = 0; i < 3; i++) {
    GXInitTexObjLOD(PLANES[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(PLANES[i], (GXTexMapID)(GX_TEXMAP0 + i));
  }
  C_MTXOrtho(PROJECTION, 0.0f, (f32)H, (f32)-PAD, (f32)(W + PAD), 0.0f, -1.0f);
  GXSetProjection(PROJECTION, GX_ORTHOGRAPHIC);
  GXSetViewport(0.0f, 0.0f, (f32)(W + 2 * PAD), (f32)H, 0.9f, 0.9f);
  GXSetScissor(0, 0, (u32)(W + 2 * PAD), (u32)H);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
  const f32 SHOWN = (f32)DW / (f32)(DW + 2 * PAD);
  f32 TOP = CARD_ORB_CENTRE * (1.0f - SHOWN);
  if (TOP < CARD_ORB_BOTTOM - SHOWN) TOP = CARD_ORB_BOTTOM - SHOWN;
  if (TOP > 1.0f - SHOWN) TOP = 1.0f - SHOWN;
  const u16 V0 = (u16)(TOP * CARD_TEX_ONE + 0.5f);
  const u16 V1 = (u16)((TOP + SHOWN) * CARD_TEX_ONE + 0.5f);
  GXBegin(GX_QUADS, GX_VTXFMT7, 4);
  GXPosition3s16(-PAD, Y, 0);
  GXTexCoord2u16(0, V0);
  GXPosition3s16(DW + PAD, Y, 0);
  GXTexCoord2u16((u16)CARD_TEX_ONE, V0);
  GXPosition3s16(DW + PAD, Y + DH, 0);
  GXTexCoord2u16((u16)CARD_TEX_ONE, V1);
  GXPosition3s16(-PAD, Y + DH, 0);
  GXTexCoord2u16(0, V1);
  GXEnd();
}
#endif

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// THPGXYuv2RgbDraw of the sdk, draws a picture of three planes. those for the colour are half as wide and high
void THPGXYuv2RgbDraw(void *Y_PLANE, void *U_PLANE, void *V_PLANE, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 SHOWN_WIDTH, s16 SHOWN_HEIGHT) {
  GXTexObj Y_TEXTURE;
  GXTexObj U_TEXTURE;
  GXTexObj V_TEXTURE;
  s32 HALF_HEIGHT;
  s32 HALF_WIDTH;

  GXInitTexObj(&Y_TEXTURE, Y_PLANE, WIDTH, HEIGHT, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
  GXInitTexObjLOD(&Y_TEXTURE, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
  GXLoadTexObj(&Y_TEXTURE, GX_TEXMAP0);
  HALF_WIDTH = WIDTH >> 1;
  HALF_HEIGHT = HEIGHT >> 1;
  GXInitTexObj(&U_TEXTURE, U_PLANE, HALF_WIDTH, HALF_HEIGHT, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
  GXInitTexObjLOD(&U_TEXTURE, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
  GXLoadTexObj(&U_TEXTURE, GX_TEXMAP1);
  GXInitTexObj(&V_TEXTURE, V_PLANE, HALF_WIDTH, HALF_HEIGHT, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
  GXInitTexObjLOD(&V_TEXTURE, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
  GXLoadTexObj(&V_TEXTURE, GX_TEXMAP2);
#ifdef PORT_AURORA
  const s32 CARD_PAD = card_margin(X);
  if (CARD_PAD > 0) {
    draw_card_wide(&Y_TEXTURE, &U_TEXTURE, &V_TEXTURE, CARD_PAD, Y, WIDTH, HEIGHT, SHOWN_WIDTH, SHOWN_HEIGHT);
    return;
  }
#endif
  GXBegin(GX_QUADS, GX_VTXFMT7, 4);
  GXPosition3s16(X, Y, 0);
  GXTexCoord2u16(0, 0);
  GXPosition3s16(X + SHOWN_WIDTH, Y, 0);
  GXTexCoord2u16(1, 0);
  GXPosition3s16(X + SHOWN_WIDTH, Y + SHOWN_HEIGHT, 0);
  GXTexCoord2u16(1, 1);
  GXPosition3s16(X, Y + SHOWN_HEIGHT, 0);
  GXTexCoord2u16(0, 1);
  GX_BATCH_END();
}
#pragma pop

#pragma force_active on
// THPGXYuv2RgbSetup of the sdk, the stages that make red, green and blue of the three planes
void THPGXYuv2RgbSetup(Rec80208244 *MODE) {
  Mtx44 PROJECTION;
  Mtx VIEW;
  u16 WIDTH;
  u16 HEIGHT;

  HEIGHT = MODE->h;
  WIDTH = MODE->w;
  PORT_MOVIE_BARS(port_chapter_movie() && !PORT_WIDE_FLAT_PICTURES());
  C_MTXOrtho(PROJECTION, 0.0f, (s32)HEIGHT, 0.0f, (s32)WIDTH, 0.0f, -1.0f);
  GXSetProjection(PROJECTION, GX_ORTHOGRAPHIC);
  GXSetViewport(PORT_2D_X(0.0f), 0.0f, (s32)WIDTH, (s32)HEIGHT, 0.9f, 0.9f);
  PORT_SCISSOR_2D(0, 0, WIDTH, HEIGHT);
  PSMTXIdentity(VIEW);
  GXLoadPosMtxImm(VIEW, GX_PNMTX0);
  GXCacheCurrentMtx(GX_PNMTX0);
  GXCacheZMode(1, GX_LEQUAL, 1);
  GXCacheBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
  GXSetDispCopyGamma(GX_GM_1_0);
  GXCacheNumChans(0);
  GXCacheNumTexGens(2);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXCacheTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXInvalidateTexAll();

  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);

  GXCacheNumTevStages(4);
  // the share of u
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C0);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_A0);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
  GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
  GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
  GXCacheTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  // the share of v
  GXCacheTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
  GXCacheTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
  GXCacheTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 0, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
  GXCacheTevAlphaOp(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
  GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
  GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_K1_A);
  GXCacheTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
  // the brightness. up to here green was in alpha
  GXCacheTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXCacheTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
  GXCacheTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE2, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXCacheTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
  // green out of alpha, red and blue as they are
  GXCacheTevOrder(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
  GXCacheTevColorIn(GX_TEVSTAGE3, GX_CC_APREV, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
  GXCacheTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
  GXCacheTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevSwapMode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K2);

  GXSetTevColorS10(GX_TEVREG0, OFFSET);
  GXSetTevKColor(GX_KCOLOR0, FROM_U);
  GXSetTevKColor(GX_KCOLOR1, FROM_V);
  GXSetTevKColor(GX_KCOLOR2, RED_AND_BLUE);
  GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
}
#pragma force_active off
