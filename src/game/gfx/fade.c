#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_batch.h"
#include "game/gx_ids.h"
#include "game/system/ease_types.h"
#include "game/system/proc_record.h"
#include "game/port_wide.h"
#ifdef __MWERKS__
#define STR_FADE_BUFFER (lbl_80275AF0 + 0x2A)
#else
PORT_C_BEGIN
extern char gap_06_80275B1A_rodata[];
PORT_C_END
#define STR_FADE_BUFFER (gap_06_80275B1A_rodata)
#endif
#include "game/gfx/fade_work.h"
#include "game/gfx/flash_work.h"
#include "game/gfx/capture_copy_work.h"
#include "game/gfx/pause_work.h"
#include "game/proto/fade.h"
#include "game/proto/gx_cache.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"
#include "game/gxcolor.h"
#include "game/gfx/fade_modes.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/system/game_flags.h"
#include "game/port_options.h"
#pragma force_active off

// what covers the whole screen for a while: the fade between scenes (E_Fade), a flash in one colour (E_Flash), the black edge that
// wipes over the screen (E_Wipe), the fade of an event that is skipped (E_ForceFade) and the picture of the scene that fades to
// half behind what comes in front of it (E_Pause). the lengths come in milliseconds and are counted in frames

/* tu file PauseToggle */
#pragma push
extern ProcWord lbl_80293A1C[];

// the MODE of E_Pause that ends it after the next picture
#define PAUSE_ENDS 0x7B

#pragma force_active on
// the picture of the scene fades to half and stays, and everything else stands still. called again it goes away. ARG0 isn't used
void PauseToggle(Proc802B0BB8 *ARG0) {
  SnapshotFadeProc *PAUSE;

  if (ProcFind(lbl_80293A1C) != NULL) {
    PAUSE = (SnapshotFadeProc *)ProcFind(lbl_80293A1C);
    PAUSE->W.MODE = PAUSE_ENDS;
  } else {
    ProcStart(lbl_80293A1C, (void *)5);
  }
}
#pragma pop

/* tu file PauseTick */
#pragma push
#pragma force_active on
void PauseTick(SnapshotFadeProc *PAUSE) {
  PAUSE->W.ALPHA = Ease(EASE_LINEAR, PAUSE->W.FROM, PAUSE->W.TO, PORT_FADE_STEP(6 - PROC_OF(PAUSE)->TIMER, 6.0f), PORT_FADE_TICKS(6.0f));
}
#pragma pop

/* tu file PauseDraw */
#pragma push
#include "game/ppcwgpipe.h"
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#include "game/mtx.h"

void GXCacheTevColorIn(s32 stage, s32 ALPHA, s32 b, s32 c, s32 d);
void GXCacheTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 reg);
void GXCacheTevAlphaIn(s32 stage, s32 ALPHA, s32 b, s32 c, s32 d);
void GXCacheTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 reg);
void GXCacheTevOrder(s32 PAUSE, s32 arg1, s32 arg2, s32 arg3);
void GXCacheNumTexGens(s32 PAUSE);
void GXCacheTexCoordGen(u32 PAUSE, u32 arg1, u32 arg2, u32 arg3);
void GXCacheNumTevStages(s32 PAUSE);
void GXCacheNumChans(u8 PAUSE);
void GXCacheChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXCacheBlendMode(s32 PAUSE, s32 arg1, s32 arg2, s32 arg3);

#ifdef PORT_GAME_SDK
void C_MTXOrtho(Mtx44 MATRIX, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXDrawDone(void);
void GXLoadPosMtxImm(Mtx MATRIX, u32 id);
void GXLoadTexObj(void *, s32);
void GXSetProjection(Mtx44 MATRIX, s32 type);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
void PSMTXTrans(Mtx MATRIX, f32, f32, f32);
#endif

#pragma force_active on
// draws the picture of the scene over everything
void PauseDraw(SnapshotFadeProc *PAUSE) {
  Mtx44 MATRIX;
  u8 ALPHA;

  C_MTXOrtho(MATRIX, 0.0f, 480.0f, 0.0f, PORT_SCREEN_WF(640.0f), 0.0f, -1000.0f);
  GXSetProjection(MATRIX, GX_ORTHOGRAPHIC);
  PSMTXTrans(MATRIX, 0.0f, 0.0f, 10.0f);
  GXLoadPosMtxImm(MATRIX, 0);
  GXCacheCurrentMtx(0);
  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(640.0f), 480.0f, 0.0f, 0.01f);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXLoadTexObj(PAUSE->W.TEXTURE, GX_TEXMAP0);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXCacheNumTevStages(1);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXCacheZMode(1, GX_LEQUAL, 0);
  ALPHA = PAUSE->W.ALPHA;
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
  GXPosition3s16(0, 0, 989);
  GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
  GXTexCoord2s16(0, 0);
  GXPosition3s16(PORT_SCREEN_W(608), 0, 989);
  GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
  GXTexCoord2s16(1, 0);
  GXPosition3s16(0, 448, 989);
  GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
  GXTexCoord2s16(0, 1);
  GXPosition3s16(PORT_SCREEN_W(608), 448, 989);
  GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
  GXTexCoord2s16(1, 1);
  GX_BATCH_END();
  if (PAUSE->W.MODE == PAUSE_ENDS) {
    GXDrawDone();
    ProcEnd(PROC_OF(PAUSE));
  }
}
#pragma pop

/* tu file PauseInit */
#pragma push
#ifdef PORT_GAME_SDK
void DCInvalidateRange(void *addr, u32 nBytes);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
void GXInitTexObj(void *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
void GXInitTexObjLOD(void *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
#endif
extern char lbl_80275AF0[];
extern ProcWord lbl_802939E8[];

#pragma opt_common_subs off
#pragma force_active on
// takes the picture of the scene: a process copies the screen at the end of this frame
void PauseInit(SnapshotFadeProc *PAUSE) {
  u32 SIZE;

  PAUSE->W.IMAGE = NULL;
  SIZE = GXGetTexBufferSize(PORT_SCREEN_W(608), 448, GX_TF_RGB565, 0, 0);
  PAUSE->W.IMAGE = ArenaAllocForFile(-SIZE, STR_FADE_BUFFER, 0);
  DCInvalidateRange(PAUSE->W.IMAGE, SIZE);
  GXInitTexObj(PAUSE->W.TEXTURE, PAUSE->W.IMAGE, PORT_SCREEN_W(608), 448, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
  GXInitTexObjLOD(PAUSE->W.TEXTURE, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
  PROC_VIEW_OF(CaptureCopyProc, ProcStart(lbl_802939E8, (Proc802B0BB8 *)6))->W.SOURCE = PROC_OF(PAUSE);
  PAUSE->W.FROM = 255.0f;
  PAUSE->W.TO = 127.0f;
  PAUSE->W.ALPHA = 0;
  PAUSE->W.MODE = 0;
}
#pragma pop

/* tu file PauseEnd */
#pragma push
#pragma force_active on
// everything goes on again
void PauseEnd(SnapshotFadeProc *PAUSE) {
  extern void PauseUnfreezeProc(sptr PROC);
  ProcForEach((void (*)(Proc802B0BB8 *))(PauseUnfreezeProc));
  ArenaFree(PAUSE->W.IMAGE);
  PAUSE->W.IMAGE = 0;
}
#pragma pop

/* tu file PauseUnfreezeProc */
#pragma push
#pragma force_active on
void PauseUnfreezeProc(sptr PROC) {
  if (ProcIsFrozen((void *)PROC) != 0) {
    ProcUnfreeze((void *)PROC);
  }
}
#pragma pop

/* tu file PauseFreezeAll */
#pragma push
#pragma force_active on
void PauseFreezeAll(SnapshotFadeProc *PAUSE) {
  extern void PauseFreezeProc(void *OBJECT);
  PAUSE->W.F36 = 0;
  ProcForEach((void (*)(Proc802B0BB8 *))(PauseFreezeProc));
}
#pragma pop

/* tu file PauseFreezeProc */
#pragma push
// the scripts, one behind the other as the code addresses them: E_Fade, E_Flash, E_Wipe, the process that copies the screen,
// E_ForceFade, the white backdrop and E_Pause
extern char lbl_80275AF7[];
extern char lbl_80275AFF[];
extern char lbl_80275B06[];
extern char lbl_80275B12[];
void FadeTick(ScreenFadeProc *FADE);
void FlashTick(ColorFadeProc802939B8 *FLASH);
void WipeTick(ScreenFadeProc *WIPE);
void FadeCopyScreen(CaptureCopyProc *COPY);
void ForceFadeTick(ScreenFadeProc *FADE);
void BackdropDraw();

ProcWord lbl_802939A0[6] = {0x2003, (ProcWord)lbl_80275AF0, 0x54911001, 0x201A, (ProcWord)&FadeTick, 0};
ProcWord lbl_802939B8[6] = {0x2003, (ProcWord)lbl_80275AF7, 0x54911001, 0x201A, (ProcWord)&FlashTick, 0};
ProcWord lbl_802939D0[6] = {0x2003, (ProcWord)lbl_80275AFF, 0x54911001, 0x201A, (ProcWord)&WipeTick, 0};
ProcWord lbl_802939E8[4] = {0x100A, 0x200F, (ProcWord)&FadeCopyScreen, 0};
ProcWord lbl_802939F8[6] = {0x2003, (ProcWord)lbl_80275B06, 0x54911001, 0x201A, (ProcWord)&ForceFadeTick, 0};
ProcWord lbl_80293A10[3] = {0x0000201A, (ProcWord)&BackdropDraw, 0x00000000};
ProcWord lbl_80293A1C[18] = {0x00002003, (ProcWord)&lbl_80275B12, 0x54911001, 0x00002004, (ProcWord)&PauseEnd, 0x0000200F, (ProcWord)&PauseInit, 0x0000100A, 0x0000200F, (ProcWord)&PauseFreezeAll, 0x0000100A, 0x00002005, (ProcWord)&PauseDraw, 0x0006101B, 0x0000201A, (ProcWord)&PauseTick, 0x0000100B, 0x00000000};

#pragma force_active on
// stops a process while E_Pause is there, but not the fades themselves and nothing in layer 0x7B
void PauseFreezeProc(void *OBJECT) {
  ProcWord *SCRIPT;

  if (((Proc802B0BB8 *)OBJECT)->LAYER != 0x7B) {
    SCRIPT = ((Proc802B0BB8 *)OBJECT)->START;
    if (SCRIPT != lbl_80293A1C && SCRIPT != lbl_802939A0 && SCRIPT != lbl_802939F8 && SCRIPT != lbl_802939E8) {
      ProcFreeze(OBJECT);
    }
  }
}
#pragma pop

/* tu file vm_RemoveBackdrop */
#pragma push
#pragma force_active on
// script call RemoveBackdrop
s32 vm_RemoveBackdrop(void) {
  ProcEndScript(lbl_80293A10);
  return 1;
}
#pragma pop

/* tu file vm_SetWhiteBackdrop */
#pragma push
#pragma force_active on
// script call SetWhiteBackdrop
s32 vm_SetWhiteBackdrop(void) {
  ProcStart(lbl_80293A10, (Proc802B0BB8 *)4);
  return 1;
}
#pragma pop

/* tu file BackdropDraw */
#pragma push
#pragma force_active on
// the backdrop: a white rectangle over the whole screen
void BackdropDraw(void) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
  Gfx2DStateTexture(0, 0x800);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, 608.0f, 448.0f);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file FadesInit */
#pragma push
// E_Fade, E_ForceFade, E_Flash and E_Wipe, which are there all the time
#ifdef __MWERKS__
extern ScreenFadeProc *lbl_803757A8;
extern ScreenFadeProc *lbl_803757AC;
extern ColorFadeProc802939B8 *lbl_803757B0;
extern ScreenFadeProc *lbl_803757B4;
#else
static ScreenFadeProc *lbl_803757A8;
static ScreenFadeProc *lbl_803757AC;
static ColorFadeProc802939B8 *lbl_803757B0;
static ScreenFadeProc *lbl_803757B4;
#endif

#pragma force_active on
// starts the four at the start of the game
void FadesInit(void) {
  lbl_803757A8 = (ScreenFadeProc *)ProcStart(lbl_802939A0, (Proc802B0BB8 *)7);
  lbl_803757AC = (ScreenFadeProc *)ProcStart(lbl_802939F8, (Proc802B0BB8 *)7);
  lbl_803757B0 = (ColorFadeProc802939B8 *)ProcStart(lbl_802939B8, (Proc802B0BB8 *)7);
  lbl_803757B0->W.STATE = 0;
  lbl_803757B4 = (ScreenFadeProc *)ProcStart(lbl_802939D0, (Proc802B0BB8 *)7);
  lbl_803757B4->W.FLAGS = 0;
}
#pragma pop

/* tu file ForceFadeGetFlags */
#pragma push
#pragma force_active on
// the FLAGS of the fade of a skipped event
u16 ForceFadeGetFlags(void) {
  return lbl_803757AC->W.FLAGS;
}
#pragma pop

/* tu file ForceFadeIsRunning */
#pragma push
#pragma force_active on
u8 ForceFadeIsRunning(void) {
  return lbl_803757AC->W.FLAGS & FADE_RUNNING;
}
#pragma pop

/* tu file ForceFadeStart */
#pragma push
#pragma force_active on
// starts the fade of a skipped event
void ForceFadeStart(s32 MODE, s32 MILLISECONDS) {
  extern void FadeBegin(ScreenFadeProc *FADE, u8 MODE, s32 MILLISECONDS);

#ifdef __MWERKS__
  (*(M2C_UNK (*)(s32, s32, s32))&(*(M2C_UNK (*)(s32, s32, s32))&FadeBegin))((*(s32 (*))&(*(s32 (*))&lbl_803757AC)), MODE, MILLISECONDS);
#else
  FadeBegin(lbl_803757AC, (u8)MODE, MILLISECONDS);
#endif
}
#pragma pop

/* tu file ForceFadeTick */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
void GXCacheTevOp(s32 stage, u32 mode);

#pragma force_active on
// E_ForceFade: draws the screen in the colour of the fade, as solid as it is now
void ForceFadeTick(ScreenFadeProc *FADE) {
  Mtx44 MATRIX;
  f32 FROM;

  if (FADE->W.ELAPSED >= FADE->W.DURATION) {
    FADE->W.FLAGS = (u16) (FADE->W.FLAGS & 0xFFFE);
    FADE->W.FLAGS = (u16) (FADE->W.FLAGS | FADE_DONE);
    FADE->W.TINT.COLOR.a = (s8) ((255.99f) * FADE->W.TO);
  }
  if (FADE->W.FLAGS & FADE_RUNNING) {
    FADE->W.ELAPSED = (u16) (FADE->W.ELAPSED + 1);
    FROM = FADE->W.FROM;
    FADE->W.TINT.COLOR.a = (s8) ((255.99f) * ((((f32) FADE->W.ELAPSED / (f32) FADE->W.DURATION) * (FADE->W.TO - FROM)) + FROM));
  }
  if (FADE->W.TINT.COLOR.a != 0) {
    C_MTXOrtho(MATRIX, 0.0f, 480.0f, 0.0f, PORT_SCREEN_WF(640.0f), 0.0f, -1000.0f);
    GXSetProjection(MATRIX, GX_ORTHOGRAPHIC);
    PSMTXTrans(MATRIX, 0.0f, 0.0f, 10.0f);
    GXLoadPosMtxImm(MATRIX, 0);
    GXCacheCurrentMtx(0);
    GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(640.0f), 480.0f, 0.0f, 0.01f);
    GXCacheMatColor(GX_COLOR0A0, FADE->W.TINT.COLOR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXCacheNumTevStages(1);
    GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXCacheNumTexGens(0);
    GXCacheNumChans(1);
    GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXCacheZMode(0, GX_LEQUAL, 0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 0);
    GXPosition3s16(PORT_SCREEN_W(608), 0, 0);
    GXPosition3s16(0, 448, 0);
    GXPosition3s16(PORT_SCREEN_W(608), 448, 0);
    GX_BATCH_END();
  }
}
#pragma pop

/* tu file FadeCopyScreen */
#pragma push
#ifdef PORT_GAME_SDK
#ifdef __MWERKS__
M2C_UNK GXCopyTex(s32, M2C_UNK);
#else
void GXCopyTex(void *DEST, u8 CLEAR);
#endif
M2C_UNK GXInvalidateTexAll();
M2C_UNK GXPixModeSync();
M2C_UNK GXSetTexCopyDst(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GXSetTexCopySrc(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
#endif

#pragma force_active on
// copies the screen into the buffer of the fade or of E_Pause that started it
void FadeCopyScreen(CaptureCopyProc *COPY) {
  Proc802B0BB8 *SOURCE;
#ifndef __MWERKS__
  u8 *IMAGE;
#endif

  SOURCE = COPY->W.SOURCE;
#ifndef __MWERKS__
  IMAGE = SOURCE->START == lbl_80293A1C ? PROC_VIEW_OF(SnapshotFadeProc, SOURCE)->W.IMAGE : PROC_VIEW_OF(ScreenFadeProc, SOURCE)->W.IMAGE;
#endif
  GXSetTexCopySrc(0, 0, PORT_SCREEN_W(608), 448);
  GXSetTexCopyDst(PORT_COPY_WIDTH(FEPOR_COPY_FADE, IMAGE, PORT_SCREEN_W(608), 448, GX_TF_RGB565), 448, GX_TF_RGB565, 0);
#ifdef __MWERKS__
  GXCopyTex((s32)(PROC_VIEW_OF(ScreenFadeProc, SOURCE))->W.IMAGE, 0);
#else
  GXCopyTex(IMAGE, 0);
#endif
  GXPixModeSync();
  GXInvalidateTexAll();
}
#pragma pop

/* tu file WipeIsRunning */
#pragma push
#pragma force_active on
// 1 while the edge moves
s32 WipeIsRunning(void) {
  u16 WAY;

  WAY = lbl_803757B4->W.FLAGS;
  if ((WAY == WIPE_COVERS) || (WAY == WIPE_UNCOVERS)) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file WipeEnd */
#pragma push
#pragma force_active on
void WipeEnd(void) {
  lbl_803757B4->W.FLAGS = WIPE_OFF;
}
#pragma pop

/* tu file WipeIn */
#pragma push
#include "game/gfx/display_flags.h"
// 1 at 50 hz, 0 at 60
static inline u8 is_50_hz(void) {
  return (lbl_80376554 & 0x60000) && !(lbl_80376554 & DISPLAY_PAL_60);
}

// how many frames a fade of this length takes
static inline s16 fade_frames(s32 MILLISECONDS) {
  f32 FRAME_LENGTH = is_50_hz() ? (20.0f) : (16.666666f);
  return PORT_FADE_TICKS((f32) MILLISECONDS / FRAME_LENGTH);
}
#pragma opt_dead_assignments off
#pragma force_active on
// the black edge leaves the screen to the left
void WipeIn(s32 MILLISECONDS) {
  ScreenFadeProc *WIPE = lbl_803757B4;
  WIPE->W.FLAGS = WIPE_UNCOVERS;
  WIPE->W.ELAPSED = 0;
  WIPE->W.DURATION = fade_frames(MILLISECONDS);
}
#pragma pop

/* tu file WipeOut */
#pragma push
#pragma opt_dead_assignments off
#pragma force_active on
// the black edge comes over the screen from the right
void WipeOut(s32 MILLISECONDS) {
  ScreenFadeProc *WIPE = lbl_803757B4;
  WIPE->W.FLAGS = WIPE_COVERS;
  WIPE->W.ELAPSED = 0;
  WIPE->W.DURATION = fade_frames(MILLISECONDS);
}
#pragma pop

/* tu file WipeTick */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

#pragma force_active on
// moves the wipe and draws it: a strip of 250 pixels that goes from clear to black, and black behind it
void WipeTick(ScreenFadeProc *WIPE) {
  Mtx44 MATRIX;
  f32 STRIP_X;
  f32 BLACK_X;
  s32 UNCOVERS;
  u8 LEFT_ALPHA;
  u8 RIGHT_ALPHA;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    switch (WIPE->W.FLAGS) {
    case WIPE_OFF:
    case WIPE_COVERED:
      return;
    case WIPE_COVERS:
      WIPE->W.FLAGS = WIPE_COVERED;
      return;
    case WIPE_UNCOVERS:
      WIPE->W.FLAGS = WIPE_OFF;
      return;
    }
  }
  switch (WIPE->W.FLAGS) {
  case WIPE_OFF:
    return;
  case WIPE_COVERS:
    WIPE->W.ELAPSED++;
    STRIP_X = Ease(EASE_LINEAR, PORT_SCREEN_WF(608.0f), -250.0f, WIPE->W.ELAPSED, WIPE->W.DURATION);
    UNCOVERS = 0;
    if (WIPE->W.ELAPSED >= WIPE->W.DURATION) {
      WIPE->W.FLAGS = WIPE_COVERED;
    }
    break;
  case WIPE_COVERED:
    STRIP_X = -250.0f;
    UNCOVERS = 0;
    break;
  case WIPE_UNCOVERS:
    WIPE->W.ELAPSED++;
    STRIP_X = Ease(EASE_LINEAR, 0.0f, (-PORT_SCREEN_WF(858.0f)), WIPE->W.ELAPSED, WIPE->W.DURATION);
    UNCOVERS = 1;
    if (WIPE->W.ELAPSED >= WIPE->W.DURATION) {
      WIPE->W.FLAGS = WIPE_OFF;
    }
    break;
  }
  C_MTXOrtho(MATRIX, 0.0f, 480.0f, 0.0f, PORT_SCREEN_WF(640.0f), 0.0f, -1000.0f);
  GXSetProjection(MATRIX, GX_ORTHOGRAPHIC);
  PSMTXTrans(MATRIX, 0.0f, 0.0f, 10.0f);
  GXLoadPosMtxImm(MATRIX, 0);
  GXCacheCurrentMtx(0);
  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(640.0f), 480.0f, 0.0f, 0.01f);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXCacheNumTexGens(0);
  GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
  GXCacheNumTevStages(1);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXCacheZMode(1, GX_LEQUAL, 0);
  if (UNCOVERS == 0) {
    LEFT_ALPHA = 0;
    RIGHT_ALPHA = 0xFF;
    BLACK_X = 250.0f + STRIP_X;
  } else if (UNCOVERS == 1) {
    BLACK_X = STRIP_X;
    LEFT_ALPHA = 0xFF;
    RIGHT_ALPHA = 0;
    STRIP_X = PORT_SCREEN_WF(608.0f) + STRIP_X;
  } else {
    return;
  }
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
#ifdef PORT_AURORA
  GXPosition3s16(STRIP_X, 0, 0);
  GXColor4u8(0, 0, 0, LEFT_ALPHA);
  GXPosition3s16((250.0f) + STRIP_X, 0, 0);
  GXColor4u8(0, 0, 0, RIGHT_ALPHA);
  GXPosition3s16(STRIP_X, 448, 0);
  GXColor4u8(0, 0, 0, LEFT_ALPHA);
  GXPosition3s16((250.0f) + STRIP_X, 448, 0);
  GXColor4u8(0, 0, 0, RIGHT_ALPHA);
  GXEnd();
#else
  GXWGFifo.s16 = STRIP_X;
  GXWGFifo.s16 = 0;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = LEFT_ALPHA;
  GXWGFifo.s16 = 250.0f + STRIP_X;
  GXWGFifo.s16 = 0;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = RIGHT_ALPHA;
  GXWGFifo.s16 = STRIP_X;
  GXWGFifo.s16 = 448;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = LEFT_ALPHA;
  GXWGFifo.s16 = 250.0f + STRIP_X;
  GXWGFifo.s16 = 448;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = RIGHT_ALPHA;
#endif
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
#ifdef PORT_AURORA
  GXPosition3s16(BLACK_X, 0, 0);
  GXColor4u8(0, 0, 0, 0xFF);
  GXPosition3s16(PORT_SCREEN_WF(608.0f) + BLACK_X, 0, 0);
  GXColor4u8(0, 0, 0, 0xFF);
  GXPosition3s16(BLACK_X, 448, 0);
  GXColor4u8(0, 0, 0, 0xFF);
  GXPosition3s16(PORT_SCREEN_WF(608.0f) + BLACK_X, 448, 0);
  GXColor4u8(0, 0, 0, 0xFF);
  GXEnd();
#else
  GXWGFifo.s16 = BLACK_X;
  GXWGFifo.s16 = 0;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0xFF;
  GXWGFifo.s16 = PORT_SCREEN_WF(608.0f) + BLACK_X;
  GXWGFifo.s16 = 0;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0xFF;
  GXWGFifo.s16 = BLACK_X;
  GXWGFifo.s16 = 448;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0xFF;
  GXWGFifo.s16 = PORT_SCREEN_WF(608.0f) + BLACK_X;
  GXWGFifo.s16 = 448;
  GXWGFifo.s16 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0;
  GXWGFifo.u8 = 0xFF;
#endif
}
#pragma pop

/* tu file FlashIsRunning */
#pragma push
#pragma force_active on
// 1 while the screen flashes
s32 FlashIsRunning(void) {
  u16 STATE;

  STATE = lbl_803757B0->W.STATE;
  if ((STATE == FLASH_IN) || (STATE == FLASH_OUT)) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file FlashStart */
#pragma push
extern GXColor lbl_8037A970;

#pragma opt_dead_assignments off
#pragma force_active on
// the screen flashes in a colour
void FlashStart(u8 RED, u8 GREEN, u8 BLUE, s32 IN_MILLISECONDS, s32 OUT_MILLISECONDS) {
  ColorFadeProc802939B8 *FLASH = lbl_803757B0;
  GXColor COLOR;

  FLASH->W.STATE = FLASH_IN;
  COLOR = lbl_8037A970;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  FLASH->W.COLOR.r = COLOR.r;
  FLASH->W.COLOR.g = COLOR.g;
  FLASH->W.COLOR.b = COLOR.b;
  FLASH->W.COLOR.a = COLOR.a;
  FLASH->W.IN_ELAPSED = 0;
  FLASH->W.IN_DURATION = fade_frames(IN_MILLISECONDS);
  FLASH->W.OUT_ELAPSED = 0;
  FLASH->W.OUT_DURATION = fade_frames(OUT_MILLISECONDS);
}
#pragma pop

/* tu file FlashTick */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

#pragma force_active on
// goes on with the flash and draws it
void FlashTick(ColorFadeProc802939B8 *FLASH) {
  Mtx44 MATRIX;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    FLASH->W.COLOR.a = 0;
    FLASH->W.STATE = FLASH_OFF;
    return;
  }
  switch (FLASH->W.STATE) {
  case FLASH_OFF:
    FLASH->W.COLOR.a = 0;
    break;
  case FLASH_IN:
    FLASH->W.IN_ELAPSED++;
    FLASH->W.COLOR.a = Ease(EASE_LINEAR, 0.0f, 255.0f, FLASH->W.IN_ELAPSED, FLASH->W.IN_DURATION);
    if (FLASH->W.IN_ELAPSED >= FLASH->W.IN_DURATION) {
      FLASH->W.STATE = FLASH_OUT;
    }
    break;
  case FLASH_OUT:
    FLASH->W.OUT_ELAPSED++;
    FLASH->W.COLOR.a = Ease(EASE_LINEAR, 255.0f, 0.0f, FLASH->W.OUT_ELAPSED, FLASH->W.OUT_DURATION);
    if (FLASH->W.OUT_ELAPSED >= FLASH->W.OUT_DURATION) {
      FLASH->W.STATE = FLASH_OFF;
    }
    break;
  }
  if (FLASH->W.COLOR.a != 0) {
    C_MTXOrtho(MATRIX, 0.0f, 480.0f, 0.0f, PORT_SCREEN_WF(640.0f), 0.0f, -1000.0f);
    GXSetProjection(MATRIX, GX_ORTHOGRAPHIC);
    PSMTXTrans(MATRIX, 0.0f, 0.0f, 10.0f);
    GXLoadPosMtxImm(MATRIX, 0);
    GXCacheCurrentMtx(0);
    GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(640.0f), 480.0f, 0.0f, 0.01f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXCacheNumTexGens(0);
    GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXCacheNumTevStages(1);
    GXCacheNumChans(1);
    GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheMatColor(GX_COLOR0A0, FLASH->W.COLOR);
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXCacheZMode(1, GX_LEQUAL, 0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 0);
    GXPosition3s16(PORT_SCREEN_W(608), 0, 0);
    GXPosition3s16(0, 448, 0);
    GXPosition3s16(PORT_SCREEN_W(608), 448, 0);
    GX_BATCH_END();
  }
}
#pragma pop

/* tu file FadeStart */
#pragma push
#pragma force_active on
// starts a fade (FadeMode). while an event is skipped the screen is at once what the fade ends in
#ifdef __MWERKS__
void FadeStart(u8 MODE, u8 MILLISECONDS) {
#else
void FadeStart(u8 MODE, s32 MILLISECONDS) {
#endif
  extern void FadeBegin(ScreenFadeProc *FADE, u8 MODE, s32 MILLISECONDS);
  if (lbl_803753B0 & EVENT_SKIPPED) {
    switch ((u8) MODE) {
    case FADE_FROM_BLACK:
      MODE = FADE_CLEAR;
      break;
    case FADE_TO_BLACK:
      MODE = FADE_BLACK;
      break;
    case FADE_FROM_WHITE:
      MODE = FADE_CLEAR;
      break;
    case FADE_TO_WHITE:
      MODE = FADE_WHITE;
      break;
    case FADE_FROM_PICTURE:
      MODE = FADE_CLEAR;
      break;
    }
    MILLISECONDS = 0;
  }

#ifdef __MWERKS__
  (*(void (*)(s32, u8, u8))&(*(void (*)(s32, u8, u8))&FadeBegin))((*(s32 (*))&(*(s32 (*))&lbl_803757A8)), MODE, MILLISECONDS);
#else
  FadeBegin(lbl_803757A8, (u8)MODE, MILLISECONDS);
#endif
}
#pragma pop

/* tu file FadeBegin */
#pragma push
#pragma opt_dead_assignments off
#pragma force_active on
// starts a fade unless one is running already
void FadeBegin(ScreenFadeProc *FADE, u8 MODE, s32 MILLISECONDS) {
  u32 SIZE;

  if (FADE->W.FLAGS & FADE_RUNNING) {
    return;
  }
  FADE->W.MODE = MODE;
  FADE->W.FLAGS = FADE_RUNNING;
  FADE->W.ELAPSED = 0;
  FADE->W.DURATION = fade_frames(MILLISECONDS);
  FADE->W.IMAGE = NULL;
  switch (FADE->W.MODE) {
  case FADE_CLEAR:
    FADE->W.FLAGS = FADE_DONE;
    FADE->W.TO = 0.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, 0);
    break;
  case FADE_BLACK:
    FADE->W.FLAGS = FADE_DONE | FADE_IS_BLACK;
    FADE->W.TO = 1.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, 0xFF);
    break;
  case FADE_FROM_BLACK:
    FADE->W.FROM = 1.0f;
    FADE->W.TO = 0.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, 0xFF);
    break;
  case FADE_TO_BLACK:
    FADE->W.FLAGS |= FADE_IS_BLACK;
    FADE->W.FROM = 0.0f;
    FADE->W.TO = 1.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, 0xFF);
    break;
  case FADE_WHITE:
    FADE->W.FLAGS = FADE_DONE | FADE_IS_WHITE;
    FADE->W.TO = 1.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, -1);
    break;
  case FADE_FROM_WHITE:
    FADE->W.FROM = 1.0f;
    FADE->W.TO = 0.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, -1);
    break;
  case FADE_TO_WHITE:
    FADE->W.FLAGS |= FADE_IS_WHITE;
    FADE->W.FROM = 0.0f;
    FADE->W.TO = 1.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, -1);
    break;
  case FADE_FROM_PICTURE:
    FADE->W.FROM = 1.0f;
    FADE->W.TO = 0.0f;
    PORT_WR32(u32, FADE->W.TINT.RGBA, -1);
    SIZE = GXGetTexBufferSize(PORT_SCREEN_W(608), 448, GX_TF_RGB565, 0, 0);
    FADE->W.IMAGE = ArenaAllocForFile(-SIZE, STR_FADE_BUFFER, 0);
    DCInvalidateRange(FADE->W.IMAGE, SIZE);
    GXInitTexObj(FADE->W.TEXTURE, FADE->W.IMAGE, PORT_SCREEN_W(608), 448, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
#ifdef PORT_AURORA
    GXInitTexObjLOD(FADE->W.TEXTURE, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
#else
    GXInitTexObjLOD((u8 *)FADE + PORT_OFFSET(ScreenFadeProc, W.TEXTURE), 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
#endif
    PROC_VIEW_OF(CaptureCopyProc, ProcStart(lbl_802939E8, (Proc802B0BB8 *)6))->W.SOURCE = (Proc802B0BB8 *)FADE;
    break;
  }
}
#pragma pop

/* tu file FadeGetFlags */
#pragma push
#pragma force_active on
// the FLAGS of the fade between scenes
u16 FadeGetFlags(void) {
  return lbl_803757A8->W.FLAGS;
}
#pragma pop

/* tu file FadeIsBlack */
#pragma push
#pragma force_active on
// 1 when the screen is all black
s32 FadeIsBlack(void) {
  u16 FLAGS = lbl_803757A8->W.FLAGS;
  s32 BLACK = 0;
  if ((FLAGS & FADE_DONE) && (FLAGS & FADE_IS_BLACK)) {
    BLACK = 1;
  }
  return BLACK;
}
#pragma pop

/* tu file FadeIsRunning */
#pragma push
#pragma force_active on
u8 FadeIsRunning(void) {
  return lbl_803757A8->W.FLAGS & FADE_RUNNING;
}
#pragma pop

/* tu file FadeTick */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

#pragma force_active on
// E_Fade: goes on with the fade and draws it, a plain colour or the last picture over the new one
void FadeTick(ScreenFadeProc *FADE) {
  Mtx44 MATRIX;

  if (FADE->W.ELAPSED >= FADE->W.DURATION || (lbl_803753B0 & EVENT_SKIPPED)) {
    FADE->W.FLAGS &= ~FADE_RUNNING;
    FADE->W.FLAGS |= FADE_DONE;
    FADE->W.TINT.COLOR.a = 255.99f * FADE->W.TO;
    if (FADE->W.IMAGE != NULL) {
      ArenaFree(FADE->W.IMAGE);
      FADE->W.IMAGE = NULL;
    }
  }
  if (FADE->W.FLAGS & FADE_RUNNING) {
    FADE->W.ELAPSED++;
    FADE->W.TINT.COLOR.a = PORT_FADE_ALPHA(FADE->W.MODE, FADE->W.ELAPSED, FADE->W.DURATION, 255.99f * (((f32)FADE->W.ELAPSED / (f32)FADE->W.DURATION) * (FADE->W.TO - FADE->W.FROM) + FADE->W.FROM));
  }
  if (FADE->W.TINT.COLOR.a != 0) {
    C_MTXOrtho(MATRIX, 0.0f, 480.0f, 0.0f, PORT_SCREEN_WF(640.0f), 0.0f, -1000.0f);
    GXSetProjection(MATRIX, GX_ORTHOGRAPHIC);
    PSMTXTrans(MATRIX, 0.0f, 0.0f, 10.0f);
    GXLoadPosMtxImm(MATRIX, 0);
    GXCacheCurrentMtx(0);
    GXSetViewport(0.0f, 0.0f, PORT_SCREEN_WF(640.0f), 480.0f, 0.0f, 0.01f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    if (FADE->W.MODE == FADE_FROM_PICTURE) {
      GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
      GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
      GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
      GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
      GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
      GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
      GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
      GXLoadTexObj(FADE->W.TEXTURE, GX_TEXMAP0);
      GXCacheNumTexGens(1);
      GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    } else {
      GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
      GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
      GXCacheNumTexGens(0);
    }
    GXCacheNumTevStages(1);
    GXCacheNumChans(1);
    GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheMatColor(GX_COLOR0A0, FADE->W.TINT.COLOR);
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXCacheZMode(1, GX_LEQUAL, 0);
    if (FADE->W.MODE != FADE_FROM_PICTURE) {
      GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
      GXPosition3s16(0, 0, 0);
      GXPosition3s16(PORT_SCREEN_W(608), 0, 0);
      GXPosition3s16(0, 448, 0);
      GXPosition3s16(PORT_SCREEN_W(608), 448, 0);
      GX_BATCH_END();
    } else {
      GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
      GXPosition3s16(0, 0, 0);
      GXTexCoord2s16(0, 0);
      GXPosition3s16(PORT_SCREEN_W(608), 0, 0);
      GXTexCoord2s16(1, 0);
      GXPosition3s16(0, 448, 0);
      GXTexCoord2s16(0, 1);
      GXPosition3s16(PORT_SCREEN_W(608), 448, 0);
      GXTexCoord2s16(1, 1);
      GX_BATCH_END();
    }
  }
}
#pragma pop
