#include "m2c/m2c_prelude.h"
#include "game/gfx/texture_palette.h"
#include "game/screen/opening_logo_script.h"
#include "game/screen/opening_logo_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/port_fast_waits.h"
#include "game/port_options.h"
#ifdef PORT_AURORA
#include "game/port_video.h"
#endif
#include "game/port_wide.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/proto/gx_cache.h"
#include "game/proto/demo_init.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/progressive_prompt.h"
#include "game/proto/eurgb60_prompt.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma pool_data off
#pragma force_active off

// the two colors that a picture of one tone goes from and to
static const GXColor WHITE_4 = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor WHITE_3 = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor RED = {0xDC, 0x00, 0x00, 0x00};
static const GXColor BLACK_0 = {0x00, 0x00, 0x00, 0xFF};
static const GXColor WHITE_0 = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor BLACK_5 = {0x00, 0x00, 0x00, 0xFF};
static const GXColor WHITE_5 = {0xFF, 0xFF, 0xFF, 0xFF};

// nothing calls this, the linker leaves it out. it puts the texts of a header in front of the ones below
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
}

#pragma force_active on
#ifdef PORT_GAME_SDK
typedef struct { u32 w[8]; } GXTexObj;
typedef struct { u32 dummy[3]; } GXTlutObj;
// what VIGetTvFormat returns
#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_EURGB60 5
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXCopyDisp(void *dest, u8 clear);
M2C_UNK GXDrawDone();
u16 GXGetTexObjHeight(GXTexObj *);
u16 GXGetTexObjWidth(GXTexObj *);
void GXLoadNrmMtxImm(Mtx, s32);
void GXLoadPosMtxImm(Mtx, s32);
void GXLoadTexMtxImm(Mtx, s32, s32);
void GXLoadTexObj(GXTexObj *, s32);
void GXLoadTlut(GXTlutObj *obj, s32 id);
void GXSetAlphaUpdate(u8);
void GXSetColorUpdate(u8);
void GXSetCopyClear(GXColor, u32);
void GXSetFog(s32, f32, f32, f32, f32, GXColor);
void GXSetPixelFmt(s32, s32);
void GXSetProjection(Mtx44, s32);
void GXSetScissorBoxOffset(s32 x, s32 y);
void GXSetTevColor(s32, GXColor);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
s32 OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
u32 OSGetProgressiveMode();
void OSPanic(const char *, int, const char *, ...);
void OSRestoreInterrupts(s32);
M2C_UNK OSSetProgressiveMode(M2C_UNK);
void PSMTXIdentity(Mtx);
void PSMTXScale(Mtx, f32, f32, f32);
void VIFlush(void);
u32 VIGetDTVStatus();
s32 VIGetTvFormat();
void VISetBlack(s32 black);
void VIWaitForRetrace(void);
s32 memcmp(const void *, const void *, u32);
void *memcpy(void *, const void *, u32);
#endif
u32 OSGetResetCode();
void *DisplayGetBetterMode(void);
void *DisplayGetUsualMode(void);
u8 ConsoleGetLanguage(void);

// the pictures in the logo file. the one after the warning about health is the line that asks for
// a button
enum {
  LOGO_WARNING,
  LOGO_PRESS_BUTTON,
  LOGO_NINTENDO,
  LOGO_DOLBY,
  LOGO_INTELLIGENT_SYSTEMS,
  LOGO_5
};

// updates until the warning goes by itself, about a minute
#define WARNING_TIME 3510

void OpeningLogoDraw(void *PROC);
void OpeningLogoWaitTick(Proc802B0BB8 *PROC);
void OpeningLogoShowIntelligentSystems(void *PROC);
void OpeningLogoShowDolby(void *PROC);
void OpeningLogoShowNintendo(void *PROC);
void OpeningLogoWarningTick(void *PROC);
void OpeningLogoShowWarning(void *PROC);
void OpeningLogoTick(void *PROC);
void OpeningLogoEnd(OpeningLogoProc *PROC);
void OpeningLogoRestoreMode(void);
void OL_Init(void);
void OpeningLogoLoadPictures(OpeningLogoProc *PROC);
void OpeningLogoFileTick(void *PROC);
void OpeningLogoPreload(void *PROC);
void OpeningLogoFreeHeap(void *PROC);
void OpeningLogoMakeHeap(void *PROC);
s32 PictureModeMessageIsOpen(void);
void PictureModeMessageOpen(void);
s32 PictureModePromptIsOpen(void);
void PictureModePromptOpen(void);
void PictureModeDecidePrompt(void);

// the logo file for each language
PORT_SECTION(".data") char *OPENING_LOGO_PATHS[7] = {
  "window/logo.cms",
  "window/logo_en.cms",
  "window/logo_de.cms",
  "window/logo_fr.cms",
  "window/logo_es.cms",
  "window/logo_it.cms",
  "window/logo_en.cms"
};

// the logos and what goes with them
PORT_SECTION(".data") ProcWord OPENING_LOGO_SCRIPT[93] = {
  0x00002003, (ProcWord)"E_OpeningLogo",
  0x0000200F, (ProcWord)&OpeningLogoMakeHeap,
  0x0000200F, (ProcWord)&OpeningLogoPreload,
  0x0000201A, (ProcWord)&OpeningLogoFileTick,
  0x0000200F, (ProcWord)&PictureModeDecidePrompt,
  0x0000200F, (ProcWord)&OpeningLogoLoadPictures,
  0x00002102, 0x00000000,
  0x0000200F, (ProcWord)&PictureModePromptOpen,
  0x00002014, (ProcWord)&PictureModePromptIsOpen,
  0x0004100A,
  0x0000200F, (ProcWord)&PictureModeMessageOpen,
  0x00002014, (ProcWord)&PictureModeMessageIsOpen,
  0x0004100A,
  0x0000200F, (ProcWord)&OL_Init,
  0x0000200F, (ProcWord)&OpeningLogoShowWarning,
  0x00002005, (ProcWord)&OpeningLogoTick,
  0x00022102, 0x000001F4,
  0x00001104,
  // a wait (OpeningLogoStaticInit)
  0x00000000,
  0x0000201A, (ProcWord)&OpeningLogoWarningTick,
  0x00032102, 0x000001F4,
  0x00001104,
  0x00002005, 0x00000000,
  0x0000200F, (ProcWord)&OpeningLogoShowNintendo,
  0x00002005, (ProcWord)&OpeningLogoTick,
  0x00022102, 0x000001F4,
  0x00001104,
  // a wait (OpeningLogoStaticInit)
  0x00000000,
  0x00032102, 0x000001F4,
  0x00001104,
  0x00002005, 0x00000000,
  0x0000200F, (ProcWord)&OpeningLogoShowDolby,
  0x00002005, (ProcWord)&OpeningLogoTick,
  0x00022102, 0x000001F4,
  0x00001104,
  // a wait (OpeningLogoStaticInit)
  0x00000000,
  0x00032102, 0x000001F4,
  0x00001104,
  0x00002005, 0x00000000,
  0x0000200F, (ProcWord)&OpeningLogoShowIntelligentSystems,
  0x00002005, (ProcWord)&OpeningLogoTick,
  0x00022102, 0x000001F4,
  0x00001104,
  // a wait (OpeningLogoStaticInit)
  0x00000000,
  0x00032102, 0x000001F4,
  0x00001104,
  0x00002005, 0x00000000,
  0x00002102, 0x00000000,
  0x0000200F, (ProcWord)&OpeningLogoRestoreMode,
  0x00012102, 0x00000000,
  0x0000200F, (ProcWord)&OpeningLogoEnd,
  0x0000200F, (ProcWord)&OpeningLogoFreeHeap,
  0x00022102, 0x0000012C,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_802978B0[5] = {
  0x00002003, (ProcWord)"E_OpeningLogoWait",
  0x0000201A, (ProcWord)&OpeningLogoWaitTick,
  0x00000000
};

// GXRenderModeObj as the console has it
// ntsc
PORT_SECTION(".data") u32 MODE_NTSC[15] = {
  0x00000000, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};
// progressive scan
PORT_SECTION(".data") u32 MODE_PROGRESSIVE[15] = {
  0x00000002, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000000, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060000, 0x15161500, 0x00000000
};
// mpal
PORT_SECTION(".data") u32 MODE_MPAL[15] = {
  0x00000008, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};
// pal with 50 hz
PORT_SECTION(".data") u32 MODE_PAL[15] = {
  0x00000004, 0x026001C0, 0x0212001B, 0x0016029A, 0x02120000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};
// pal with 60 hz
PORT_SECTION(".data") u32 MODE_PAL_60[15] = {
  0x00000014, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};

// shows the logos in front of the game, and the caller waits
void OpeningLogoOpen(sptr PARENT) {
  ProcStartBlocking(lbl_802978B0, (void *)PARENT);
  ProcStart(OPENING_LOGO_SCRIPT, (void *)5);
}

void OpeningLogoWaitTick(Proc802B0BB8 *PROC) {
  if (ProcFind(OPENING_LOGO_SCRIPT) == 0U) {
    ProcWake(PROC);
  }
}

void OpeningLogoShowIntelligentSystems(void *PROC) {
  ((OpeningLogoProc *)PROC)->W.IMAGE = LOGO_INTELLIGENT_SYSTEMS;
}

void OpeningLogoShowDolby(void *PROC) {
  ((OpeningLogoProc *)PROC)->W.IMAGE = LOGO_DOLBY;
}

void OpeningLogoShowNintendo(void *PROC) {
  ((OpeningLogoProc *)PROC)->W.IMAGE = LOGO_NINTENDO;
  PORT_SKIP_LOGOS((Proc802B0BB8 *)PROC, OPENING_LOGO_SCRIPT, 80);
}

// the warning is there: the line below it blinks until a button is pressed
void OpeningLogoWarningTick(void *PROC) {
  s32 HELD;
  u32 TICK;

  ((OpeningLogoProc *)PROC)->W.BLINK = 1;
  TICK = ((OpeningLogoProc *)PROC)->W.BLINK_TICK + 1;
  ((OpeningLogoProc *)PROC)->W.BLINK_TICK = TICK;
  if (TICK >= WARNING_TIME ||
      (HELD = PLAYER_PAD->held, PORT_SKIP_INTRO_PRESS((((HELD & (PLAYER_PAD->prev ^ HELD) & PAD_ALL_KEYS) == 0) == 0)))) {
    ((OpeningLogoProc *)PROC)->W.BLINK_TICK = 0U;
    ProcWake((Proc802B0BB8 *)PROC);
  }
}

void OpeningLogoShowWarning(void *PROC) {
  ((OpeningLogoProc *)PROC)->W.IMAGE = LOGO_WARNING;
}

void OpeningLogoTick(void *PROC) {
  OpeningLogoDraw(PROC);
}

// the clear color and the fog color of each picture, white or black
extern GXColor lbl_8037A998;
extern GXColor lbl_8037A99C;
extern GXColor lbl_8037A9A0;
extern GXColor lbl_8037A9A4;
extern GXColor lbl_8037A9A8;
extern GXColor lbl_8037A9AC;
extern GXColor lbl_8037A9B4;
extern GXColor lbl_8037A9B8;
extern GXColor lbl_8037A9C0;
extern GXColor lbl_8037A9C4;
extern GXColor lbl_8037A9B0;
extern GXColor lbl_8037A9BC;

// everything that draws a picture ends up inside OpeningLogoDraw and OpeningLogoDrawWarning
#pragma always_inline on
static inline void put_vertex(const s16 X, const s16 Y, const s16 Z, const s16 S, const s16 T) {
  GXPosition3s16(X, Y, Z);
  GXTexCoord2s16(S, T);
}

static inline void draw_quad(const s16 X0, const s16 Y0, const s16 X1, const s16 Y1) {
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  put_vertex(X0, Y0, -100, 0, 0);
  put_vertex(X1, Y0, -100, X1 - X0, 0);
  put_vertex(X1, Y1, -100, X1 - X0, Y1 - Y0);
  put_vertex(X0, Y1, -100, 0, Y1 - Y0);
  GX_BATCH_END();
}

// the whole screen for a picture, one unit for a pixel. TOP is the line at the upper edge
#define SET_UP_SCREEN(PROJECTION, CLEAR, FOG, TOP) \
  GXSetViewport(PORT_2D_X(0.0f), 0.0f, 608.0f, 448.0f, -1.0f, 1.0f); \
  GXSetCopyClear(CLEAR, 0xFFFFFF); \
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, FOG); \
  use_screen(PROJECTION, TOP)

static inline void use_screen(Mtx44 PROJECTION, f32 TOP) {
  GXSetColorUpdate(1);
  GXSetAlphaUpdate(1);
  GXCacheZMode(1, GX_LEQUAL, 1);
  GXCacheZCompLoc(1);
  GXCacheAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
  C_MTXOrtho(PROJECTION, TOP, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
  GXSetProjection(PROJECTION, GX_ORTHOGRAPHIC);
  GXCacheCullMode(GX_CULL_NONE);
  GXClearVtxDesc();
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheChanCtrl(GX_COLOR1A1, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTevStages(1);
}

// the picture says how far a pixel goes from one color to the other
#define USE_TWO_COLORS(FROM, TO) \
  use_texture_between_colors(); \
  GXSetTevColor(GX_TEVREG0, FROM); \
  GXSetTevColor(GX_TEVREG1, TO)

static inline void use_texture_between_colors(void) {
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

// one color, cut out by the alpha of the picture
#define USE_ONE_COLOR(COLOR) \
  use_alpha_of_texture(); \
  GXCacheMatColor(GX_COLOR0, COLOR)

static inline void use_alpha_of_texture(void) {
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

// texture coordinates in texels
static inline void use_texels(Mtx MATRIX, GXTexObj *TEXTURE) {
  u16 WIDTH = GXGetTexObjWidth(TEXTURE);
  u16 HEIGHT = GXGetTexObjHeight(TEXTURE);
  GXCacheNumTexGens(1);
  PSMTXScale(MATRIX, 1.0f / WIDTH, 1.0f / HEIGHT, 1.0f);
  GXLoadTexMtxImm(MATRIX, GX_TEXMTX0, GX_MTX2x4);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
}

static inline void use_no_transform(Mtx MATRIX) {
  PSMTXIdentity(MATRIX);
  GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
  GXLoadNrmMtxImm(MATRIX, GX_PNMTX0);
  GXCacheCurrentMtx(GX_PNMTX0);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
}

static inline void use_image(OpeningLogoProc *PROC, Mtx MATRIX, GXTexObj *TEXTURE) {
  TexturesInitTexObj(PROC->W.PALETTE, TEXTURE, PROC->W.IMAGE);
  GXLoadTexObj(TEXTURE, GX_TEXMAP0);
  use_texels(MATRIX, TEXTURE);
}

static inline void draw_nintendo(OpeningLogoProc *PROC) {
  Mtx44 PROJECTION;
  Mtx MATRIX;
  GXTexObj TEXTURE;

  SET_UP_SCREEN(PROJECTION, lbl_8037A9A8, lbl_8037A9AC, -23.0f);
  USE_TWO_COLORS(lbl_8037A9B0, RED);
  use_image(PROC, MATRIX, &TEXTURE);
  use_no_transform(MATRIX);
  draw_quad(117, 154, 493, 258);
}

static inline void draw_dolby(OpeningLogoProc *PROC) {
  Mtx44 PROJECTION;
  Mtx MATRIX;
  GXTexObj TEXTURE;

  SET_UP_SCREEN(PROJECTION, lbl_8037A9A0, lbl_8037A9A4, 0.0f);
  USE_ONE_COLOR(WHITE_3);
  use_image(PROC, MATRIX, &TEXTURE);
  use_no_transform(MATRIX);
  draw_quad(180, 150, 412, 262);
}

static inline void draw_intelligent_systems(OpeningLogoProc *PROC) {
  Mtx44 PROJECTION;
  Mtx MATRIX;
  GXTexObj TEXTURE;

  SET_UP_SCREEN(PROJECTION, lbl_8037A998, lbl_8037A99C, 0.0f);
  USE_ONE_COLOR(WHITE_4);
  use_image(PROC, MATRIX, &TEXTURE);
  use_no_transform(MATRIX);
  draw_quad(0, 176, 608, 272);
}

static inline void draw_logo_5(OpeningLogoProc *PROC) {
  Mtx44 PROJECTION;
  Mtx MATRIX;
  GXTexObj TEXTURE;

  SET_UP_SCREEN(PROJECTION, lbl_8037A9C0, lbl_8037A9C4, -23.0f);
  USE_TWO_COLORS(BLACK_5, WHITE_5);
  use_image(PROC, MATRIX, &TEXTURE);
  use_no_transform(MATRIX);
  draw_quad(0, 0, 608, 448);
}

void OpeningLogoDrawWarning(OpeningLogoProc *PROC);
void OpeningLogoDraw(void *PROC) {
#ifdef FEPOR_RUNTIME
  static s32 LAST_IMAGE = -1;
  const s32 IMAGE = ((OpeningLogoProc *)PROC)->W.IMAGE;
  if (IMAGE != LAST_IMAGE) {
    static const char *NAMES[] = {
      "opening-health", NULL, "opening-nintendo", "opening-dolby", "opening-intelligent-systems", "opening-5"
    };
    LAST_IMAGE = IMAGE;
    if (IMAGE >= 0 && IMAGE < (s32)(sizeof(NAMES) / sizeof(*NAMES)) && NAMES[IMAGE]) {
      fepor_capture_milestone(NAMES[IMAGE], 600);
    }
  }
#endif
  switch (((OpeningLogoProc *)PROC)->W.IMAGE) {
  case LOGO_WARNING:
    OpeningLogoDrawWarning((OpeningLogoProc *)PROC);
    break;
  case LOGO_NINTENDO:
    draw_nintendo((OpeningLogoProc *)PROC);
    break;
  case LOGO_DOLBY:
    draw_dolby((OpeningLogoProc *)PROC);
    break;
  case LOGO_INTELLIGENT_SYSTEMS:
    draw_intelligent_systems((OpeningLogoProc *)PROC);
    break;
  case LOGO_5:
    draw_logo_5((OpeningLogoProc *)PROC);
    break;
  }
}

static inline GXColor with_alpha(GXColor COLOR, u8 ALPHA) {
  COLOR.a = ALPHA;
  return COLOR;
}

// a second from dark to light and back
#define BLINK_TIME 60

// the warning about health, and below it the line that asks for a button
void OpeningLogoDrawWarning(OpeningLogoProc *PROC) {
  Mtx44 PROJECTION;
  Mtx MATRIX;
  Mtx LINE_MATRIX;
  GXTexObj TEXTURE;
  GXTlutObj PALETTE;
  u8 ALPHA;

  SET_UP_SCREEN(PROJECTION, lbl_8037A9B4, lbl_8037A9B8, -23.0f);
  USE_TWO_COLORS(BLACK_0, WHITE_0);
  TexturesInitTexObjCI(PROC->W.PALETTE, &TEXTURE, &PALETTE, 0, PROC->W.IMAGE);
  GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
  GXLoadTlut(&PALETTE, 0);
  use_texels(MATRIX, &TEXTURE);
  use_no_transform(MATRIX);
  draw_quad(0, 0, 608, 448);
  if (PROC->W.BLINK) {
    u32 TICK = PROC->W.BLINK_TICK % BLINK_TIME;
    if (TICK < BLINK_TIME / 2) {
      ALPHA = 255.99f * (TICK / 30.0f);
    } else {
      ALPHA = 0xFF - (s32)(255.99f * ((TICK - BLINK_TIME / 2) / 30.0f));
    }
    GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColor(GX_TEVREG0, with_alpha(lbl_8037A9BC, ALPHA));
    TexturesInitTexObj(PROC->W.PALETTE, &TEXTURE, PROC->W.IMAGE + 1);
    GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
    use_texels(LINE_MATRIX, &TEXTURE);
    draw_quad(0, 359, 608, 407);
  }
}

void OpeningLogoEnd(OpeningLogoProc *PROC) {
  TexturesReleaseSlot(&PROC->W.PALETTE);
  lbl_803753B0 |= LOGOS_SEEN;
}

// the picture modes of the logos: a field of its own for the logo process, and two that the game keeps (DisplayInit)
extern u8 lbl_8032ABC8[];
#ifdef PORT_AURORA
static GXRenderModeObj SAVED_MODE;
#define SAVED_RENDER_MODE (&SAVED_MODE)
#define APPLY_RENDER_MODE(WORDS) fepor_apply_packed_render_mode(WORDS)
#else
void DemoReInit(void *MODE);
#define SAVED_RENDER_MODE lbl_8032ABC8
#define APPLY_RENDER_MODE(WORDS) DemoReInit(WORDS)
#endif
#define RENDER_MODE_SIZE 0x3C
// two seconds for the television to follow
#define MODE_CHANGE_TIME 120

static inline void set_pal_mode(u32 MODE) {
  lbl_80376554 &= ~(DISPLAY_PAL | DISPLAY_PAL_60);
  lbl_80376554 |= MODE;
}

extern GXColor lbl_8037A9CC;

// after the logos: the mode the game had before, or the one the player has picked
void OpeningLogoRestoreMode(void) {
  s32 i;

  if (!(lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60))) {
    if (!(lbl_80376554 & DISPLAY_DONT_ASK)) {
      if (lbl_80376554 & DISPLAY_PROGRESSIVE) memcpy(SAVED_RENDER_MODE, DisplayGetBetterMode(), RENDER_MODE_SIZE);
      else memcpy(SAVED_RENDER_MODE, DisplayGetUsualMode(), RENDER_MODE_SIZE);
    }
  } else if (!(lbl_80376554 & DISPLAY_DONT_ASK)) {
    if (lbl_80376554 & DISPLAY_60_HZ) {
      memcpy(SAVED_RENDER_MODE, DisplayGetBetterMode(), RENDER_MODE_SIZE);
      set_pal_mode(DISPLAY_PAL_60);
    } else {
      memcpy(SAVED_RENDER_MODE, DisplayGetUsualMode(), RENDER_MODE_SIZE);
      set_pal_mode(DISPLAY_PAL);
    }
  }
  if (memcmp(SAVED_RENDER_MODE, DemoGetRenderMode(), RENDER_MODE_SIZE) != 0) {
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    DemoReInit(SAVED_RENDER_MODE);
    if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
      for (i = 0; i < MODE_CHANGE_TIME; i++) VIWaitForRetrace();
    }
    GXSetScissorBoxOffset(0, 0);
    GXSetCopyClear(lbl_8037A9CC, 0xFFFFFF);
    GXCopyDisp(DemoGetCurrentBuffer(), 1);
    VISetBlack(0);
    VIFlush();
    VIWaitForRetrace();
  }
  lbl_80376554 |= DISPLAY_PICKED;
}

// what the game hands over to itself with a reset, when the highest bit is set (GameReset): the pick and whether to ask for it
// again, for an ntsc and for a pal television
#define RESET_PROGRESSIVE 0x1
#define RESET_ASK_NTSC 0x2
#define RESET_60_HZ 0x10
#define RESET_ASK_PAL 0x20

// the mode the logos show in, the picked one when there was a pick
void OL_Init(void) {
  s32 FORMAT;
  s32 i;
  s32 FLAGS;

  VISetBlack(1);
  memcpy(SAVED_RENDER_MODE, DemoGetRenderMode(), RENDER_MODE_SIZE);
  GXDrawDone();
  VIFlush();
  VIWaitForRetrace();
  FORMAT = VIGetTvFormat();
  switch (FORMAT) {
  case VI_NTSC:
    if ((OSGetResetCode() >> 31) == 0 || (OSGetResetCode() & RESET_ASK_NTSC)) {
      FLAGS = lbl_80376554;
      if (!(FLAGS & DISPLAY_DONT_ASK) && (FLAGS & DISPLAY_PROGRESSIVE)) {
        APPLY_RENDER_MODE(MODE_PROGRESSIVE);
      } else {
        APPLY_RENDER_MODE(MODE_NTSC);
      }
    } else if (!(OSGetResetCode() & RESET_PROGRESSIVE)) {
      APPLY_RENDER_MODE(MODE_NTSC);
    } else {
      APPLY_RENDER_MODE(MODE_PROGRESSIVE);
    }
    break;
  case VI_MPAL:
    APPLY_RENDER_MODE(MODE_MPAL);
    break;
  case VI_EURGB60:
  case VI_PAL:
    if ((OSGetResetCode() >> 31) == 0 || (OSGetResetCode() & RESET_ASK_PAL)) {
      FLAGS = lbl_80376554;
      if (!(FLAGS & DISPLAY_DONT_ASK) && (FLAGS & DISPLAY_60_HZ)) {
        APPLY_RENDER_MODE(MODE_PAL_60);
        set_pal_mode(DISPLAY_PAL_60);
      } else {
        APPLY_RENDER_MODE(MODE_PAL);
        set_pal_mode(DISPLAY_PAL);
      }
    } else if (!(OSGetResetCode() & RESET_60_HZ)) {
      APPLY_RENDER_MODE(MODE_PAL);
      set_pal_mode(DISPLAY_PAL);
    } else {
      APPLY_RENDER_MODE(MODE_PAL_60);
      set_pal_mode(DISPLAY_PAL_60);
    }
    break;
  default:
    OSPanic("opening_logo.cpp", 0x59B, "OL_Init: invalide TV format");
    break;
  }
  VIFlush();
  if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
    i = 0;
    do {
      VIWaitForRetrace();
      i += 1;
    } while (i < MODE_CHANGE_TIME);
  }
  VISetBlack(0);
  VIFlush();
  VIWaitForRetrace();
  lbl_80376554 |= DISPLAY_PICKED;
}

extern GXColor lbl_8037A9C8;

// takes the logo file out of the cache, with the thread that reads it held up, and shows a black screen
void OpeningLogoLoadPictures(OpeningLogoProc *PROC) {
  GXColor COLOR;
  s32 INTERRUPTS;

  INTERRUPTS = OSDisableInterrupts();
  OSDisableScheduler();
  OSRestoreInterrupts(INTERRUPTS);
  CacheSetHeap((s8)PROC->W.LOGO_HEAP);
  PROC->W.PALETTE = NULL;
  TexturesLoadSlotWithFlags(&PROC->W.PALETTE, OPENING_LOGO_PATHS[ConsoleGetLanguage()], 4);
  CacheSetHeap((s8)PROC->W.PREVIOUS_HEAP);
  INTERRUPTS = OSDisableInterrupts();
  OSEnableScheduler();
  OSRestoreInterrupts(INTERRUPTS);
  PROC->W.IMAGE = LOGO_WARNING;
  PROC->W.BLINK = 0;
  PROC->W.BLINK_TICK = 0;
  VISetBlack(0);
  GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
  GXSetScissorBoxOffset(0, 0);
  COLOR = lbl_8037A9C8;
  GXSetCopyClear(COLOR, 0xFFFFFF);
  GXCopyDisp(DemoGetCurrentBuffer(), 1);
  GXDrawDone();
  VIFlush();
  VIWaitForRetrace();
}

void OpeningLogoFileTick(void *PROC) {
  if (CacheIsReady(OPENING_LOGO_PATHS[ConsoleGetLanguage()])) {
    ProcWake(PROC);
  }
}

void OpeningLogoPreload(void *PROC) {
  s32 INTERRUPTS;
  s32 INTERRUPTS_2;

  INTERRUPTS = OSDisableInterrupts();
  OSDisableScheduler();
  OSRestoreInterrupts(INTERRUPTS);
  CacheSetHeap((s8)((OpeningLogoProc *)PROC)->W.LOGO_HEAP);
  CachePreloadWithFlags(OPENING_LOGO_PATHS[ConsoleGetLanguage()], 4);
  CacheSetHeap((s8)((OpeningLogoProc *)PROC)->W.PREVIOUS_HEAP);
  INTERRUPTS_2 = OSDisableInterrupts();
  OSEnableScheduler();
  OSRestoreInterrupts(INTERRUPTS_2);
}

void OpeningLogoFreeHeap(void *PROC) {
  CacheSweepHeap((s8)((OpeningLogoProc *)PROC)->W.LOGO_HEAP);
  ArenaDestroyHighHeap();
  ArenaUseHeap(((OpeningLogoProc *)PROC)->W.PREVIOUS_HEAP);
  CacheSetHeap((s8)((OpeningLogoProc *)PROC)->W.PREVIOUS_HEAP);
}

// a heap for the logo file, which the two messages about the picture mode use too
void OpeningLogoMakeHeap(void *PROC) {
  ((OpeningLogoProc *)PROC)->W.PREVIOUS_HEAP = ArenaGetHeap();
  ((OpeningLogoProc *)PROC)->W.LOGO_HEAP = ArenaCreateHighHeap("LOGO", 0xC0000);
  ArenaUseHeap(((OpeningLogoProc *)PROC)->W.PREVIOUS_HEAP);
  CacheSetHeap((s8)((OpeningLogoProc *)PROC)->W.PREVIOUS_HEAP);
}

// a pal television is asked about 60 hz, an ntsc one about progressive scan. the question comes first (PictureModePromptOpen) and then a
// message with the answer (PictureModeMessageOpen). these two tell whether the message and the question are still there
s32 PictureModeMessageIsOpen(void) {
  if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    return EuRgb60MessageIsOpen();
  }
  return ProgressiveMessageIsOpen();
}

void PictureModeMessageOpen(void) {
  if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    EuRgb60MessageStart();
    return;
  }
  ProgressiveMessageStart();
}

s32 PictureModePromptIsOpen(void) {
  if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    return EuRgb60PromptIsOpen();
  }
  return ProgressivePromptIsOpen();
}

void PictureModePromptOpen(void) {
  if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    EuRgb60PromptStart();
    return;
  }
  ProgressivePromptStart();
}

// whether the player is asked. for progressive scan the cable has to be able to carry it, and either the console has it switched
// on already or b is held
void PictureModeDecidePrompt(void) {
  u8 ASK;

  if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    if ((OSGetResetCode() >> 31) == 0 || (OSGetResetCode() & RESET_ASK_PAL)) {
      lbl_80376554 &= ~DISPLAY_DONT_ASK;
      return;
    }
    lbl_80376554 |= DISPLAY_DONT_ASK;
    return;
  }
  if (lbl_80376554 & DISPLAY_NTSC) {
    ASK = 0;
    if ((OSGetResetCode() >> 31) == 0 || (OSGetResetCode() & RESET_ASK_NTSC)) {
      if (VIGetDTVStatus() != 0U) {
        if (OSGetProgressiveMode() == 1U || (PLAYER_PAD->held & PAD_KEY_B)) {
          ASK = 1;
        }
      } else {
        OSSetProgressiveMode(0);
        lbl_80376554 &= ~DISPLAY_PROGRESSIVE;
      }
    }
    if (ASK == 0) {
      lbl_80376554 |= DISPLAY_DONT_ASK;
      return;
    }
    lbl_80376554 &= ~DISPLAY_DONT_ASK;
    return;
  }
  if (lbl_80376554 & DISPLAY_MPAL) {
    lbl_80376554 |= DISPLAY_DONT_ASK;
  }
}
