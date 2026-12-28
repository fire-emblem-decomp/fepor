#include "m2c/m2c_prelude.h"
#include "game/gx_batch.h"
#include "game/port_wide.h"
#include "game/debug/debug_settings.h"
#ifdef PORT_AURORA
#include "game/port_boot.h"
#include "game/port_map_pace.h"
#include "game/port_update_pace.h"
#endif
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/console_init.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/GCamera.h"
#include "game/proto/gx_cache.h"
#include "game/proto/demo_init.h"
#include "game/proto/fade.h"
#include "game/proto/debug_overlays.h"
#include "game/proto/sound.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/proto/video.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/system/proc_commands.h"
#include "game/gxcolor.h"
#include "game/gx_ids.h"
#pragma force_active off
PORT_SECTION(".sdata2") const GXColor lbl_80376F58__raw = {0, 0, 0, 0xFF};
#define lbl_80376F58 lbl_80376F58__raw
// the numbers of this file, each named by its value
static const u32 lbl_80376F5C__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_80376F5C__raw)
static const u32 lbl_80376F60__raw = 0x43E00000;
#define K_448 (*(const f32 *)&lbl_80376F60__raw)
static const u32 lbl_80376F64__raw = 0x44180000;
#define K_608 (*(const f32 *)&lbl_80376F64__raw)
static const u32 lbl_80376F68__raw = 0xC2C80000;
#define K_MINUS_100 (*(const f32 *)&lbl_80376F68__raw)
static const u32 lbl_80376F6C__raw = 0x3F000000;
#define K_0_5 (*(const f32 *)&lbl_80376F6C__raw)
static const u32 lbl_80376F70__raw = 0x41200000;
#define K_10 (*(const f32 *)&lbl_80376F70__raw)
static const u32 lbl_80376F74__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80376F74__raw)
static const u32 lbl_80376F80__raw = 0x3F7D70A4;
#define K_0_99 (*(const f32 *)&lbl_80376F80__raw)
static const u32 lbl_80376F84__raw = 0x3C23D70A;
#define K_0_01 (*(const f32 *)&lbl_80376F84__raw)

/* tu file DiscWatchThread */
#pragma push
/* tu file DiscWatchThread */
#pragma push
#include "game/mtx.h"
typedef volatile union { s16 s16; } WGPipe;
#define GXWGFifo (*(WGPipe *)0xCC008000)

#ifdef __MWERKS__
char *DiscMessageGet(s32);
#else
#include "game/proto/rom_font.h"
#endif

#ifdef PORT_GAME_SDK
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
s32 DVDCheckDisk(void);
s32 DVDGetDriveStatus(void);
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXLoadNrmMtxImm(Mtx, u32);
void GXLoadPosMtxImm(Mtx, u32);
void GXSetAlphaUpdate(u8);
void GXSetColorUpdate(u8);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor *color);
void GXSetProjection(Mtx44, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
s32 OSSuspendThread(void *);
void PADControlMotor(s32, u32);
void PSMTXIdentity(Mtx);
void VIWaitForRetrace(void);
#endif
extern volatile u8 lbl_80375450;
#include "game/system/sound_thread_flag.h"
extern GXColor lbl_8037A900;

#ifdef PORT_GAME_SDK
static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
  GXWGFifo.s16 = x;
  GXWGFifo.s16 = y;
  GXWGFifo.s16 = z;
}
#endif

// the texts of DiscMessageGet, for what is wrong with the disc
enum DiscMessage {
  DISC_IS_FINE = -1,
  DISC_COVER_OPEN,
  DISC_MISSING,
  DISC_WRONG,
  DISC_UNREADABLE,
  DISC_FATAL_ERROR
};

#pragma opt_common_subs off
#pragma force_active on
// the thread that watches the disc drive. when the disc can't be read it draws a message over the game, whose loop stands still
// as long as lbl_80375450 is set
void DiscWatchThread(void) {
  Mtx44 PROJECTION;
  Mtx IDENTITY;
  s32 STATE;
  s32 MESSAGE;
  const char *TEXT;
  s32 WIDTH;
  s32 HEIGHT;
  GXColor FOG_COLOR;
  GXColor TEXT_COLOR;

  for (;;) {
    MESSAGE = DISC_IS_FINE;
    STATE = DVDGetDriveStatus();
    switch (STATE) {
    case 5:
      MESSAGE = DISC_COVER_OPEN;
      break;
    case 4:
      MESSAGE = DISC_MISSING;
      break;
    case 6:
      MESSAGE = DISC_WRONG;
      break;
    case 11:
      MESSAGE = DISC_UNREADABLE;
      break;
    case -1:
      MESSAGE = DISC_FATAL_ERROR;
      break;
    }
    // the message shows from here on, and the pad of the player stops shaking
    if (MESSAGE >= 0 && DVDCheckDisk() == 0) {
      lbl_80375450 = 1;
      PADControlMotor(PLAYER_PAD->chan, 2);
    } else if (MESSAGE < 0 && DVDCheckDisk() != 0) {
      lbl_80375450 = 0;
    }
    // the sound stops as well
    if (MESSAGE >= 0) {
      SndMute();
    } else {
      SndUnmute();
    }
    if (lbl_803753B0 & CARD_BUSY) {
      lbl_80375450 = 0;
    }
    if (lbl_80375450 && MESSAGE >= 0) {
      if (STATE == -1) {
        OSSuspendThread(lbl_80375454);
      }
#ifdef PORT_AURORA
      if (!fepor_begin_game_frame()) {
        VIWaitForRetrace();
        continue;
      }
#endif
      TEXT = DiscMessageGet(MESSAGE);
      WIDTH = DiscMessageWidth(TEXT);
      HEIGHT = DiscMessageHeight(TEXT);
      DemoBeforeRender();
      FOG_COLOR = lbl_8037A900;
#ifdef PORT_GAME_SDK
      GXSetFog(GX_FOG_NONE, K_0, K_0, K_0, K_0, &FOG_COLOR);
#else
      // aurora takes the color by value. the game prototype spells the eabi pointer to a copy
      GXSetFog(GX_FOG_NONE, K_0, K_0, K_0, K_0, FOG_COLOR);
#endif
      GXSetColorUpdate(1);
      GXSetAlphaUpdate(1);
      GXCacheZMode(1, GX_LEQUAL, 1);
      GXCacheZCompLoc(1);
      GXCacheAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
      C_MTXOrtho(PROJECTION, K_0, K_448, K_0, PORT_SCREEN_WF(K_608), K_0, K_MINUS_100);
      GXSetProjection(PROJECTION, GX_ORTHOGRAPHIC);
      GXCacheCullMode(GX_CULL_NONE);
      PSMTXIdentity(IDENTITY);
      GXLoadPosMtxImm(IDENTITY, 0);
      GXLoadNrmMtxImm(IDENTITY, 0);
      GXCacheCurrentMtx(0);
      GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
      GXClearVtxDesc();
      GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
      GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
      GXCacheNumChans(1);
      GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
      GXCacheMatColor(GX_COLOR0A0, lbl_80376F58);
      GXCacheNumTevStages(1);
      GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
      GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
      GXCacheNumTexGens(1);
      GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
      // the whole screen goes black
      GXBegin(GX_QUADS, GX_VTXFMT0, 4);
      GXPosition3s16(0, 0, 0x5A);
      GXPosition3s16(PORT_SCREEN_W(0x260), 0, 0x5A);
      GXPosition3s16(PORT_SCREEN_W(0x260), 0x1C0, 0x5A);
      GXPosition3s16(0, 0x1C0, 0x5A);
      GX_BATCH_END();
      TEXT_COLOR = *TextColorGet(1);
      DiscMessageDraw(&TEXT_COLOR, TEXT, PORT_2D_X((f32)(0x260 - WIDTH) * K_0_5), (f32)(0x1C0 - HEIGHT) * K_0_5, K_10, K_1);
      DemoDoneRender();
      if (STATE == -1) {
        // nothing helps but the power switch
        for (;;) {
          VIWaitForRetrace();
        }
      }
      PadUpdate();
      GameCheckReset();
      continue;
    }
    if (lbl_80375450) {
      GameCheckReset();
    }
    VIWaitForRetrace();
  }
}
#pragma pop
#pragma pop

/* tu file main */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on

/* tu file main */
#pragma push
void RomFontInit(void);

void ProcInitGameCommands(void);

#ifdef PORT_GAME_SDK
s32 EXIGetType(s32, s32, u32 *);
void LCEnable(void);
s32 OSCreateThread(void *, void *(*)(void *), void *, void *, u32, s32, u16);
void *OSGetCurrentThread(void);
u32 OSGetTick(void);
s32 OSResumeThread(void *);
void OSYieldThread(void);
char *strcpy(char *, const char *);
#endif
#ifdef PORT_AURORA
void SoundThread(void);
#else
void *SoundThread(void *);
#endif
#ifdef PORT_GAME_SDK
u8 lbl_802B9320[0x318];
#else
OSThread lbl_802B9320[1];
#endif
// the stacks and the thread record of the two threads that main starts: thread1 watches the disc drive, lbl_802B9320 plays
// the sound
static u8 stack0[0x1000];
PORT_SECTION(".data") static u8 STORAGE_PADDING[8];
PORT_ALIGNED(32, static u8 f1320[0x40]);
static char f1360[0x20];
#ifdef PORT_GAME_SDK
static u8 thread1[0x318];
#else
static OSThread thread1[1];
#endif
static u8 stack1[0x1000];
static void MAIN_STORAGE_ORDER(void) {
  void *volatile POINTER;
  POINTER = &lbl_802B9320;
  POINTER = &stack0;
  POINTER = &STORAGE_PADDING;
  POINTER = &f1320;
  POINTER = &f1360;
  POINTER = &thread1;
  POINTER = &stack1;
}
#include "game/debug/debug_show_flags.h"

#pragma force_active on
// c++ wants int main, the port starts the game through fe9_main
#ifndef __MWERKS__
#define main fe9_main
#endif
// starts everything up and runs the game, one turn of the loop for each picture: draws what the last tick left behind, reads
// the pads, runs the processes for the next tick and shows the picture. the calls in the 800A0000s take the times for the
// debug display
void main(void) {
  u32 EXI_DEVICE;

  lbl_80375454 = OSGetCurrentThread();
  LCEnable();
  PadInit();
  DisplayInit();
  DemoEnableHangWorkaround(5U);
  RomFontInit();
#ifdef PORT_AURORA
  fepor_start_retrace_thread("DiscWatchThread", DiscWatchThread);
#else
  OSCreateThread(thread1, (void *(*)(void *))DiscWatchThread, 0, stack1 + 0x1000, 0x1000, 0x10, 1);
  OSResumeThread(thread1);
#endif
  IdentInit();
  CacheInit();
  DecodeInit();
#ifdef PORT_AURORA
  fepor_boot_phase("cache and video decoder started");
#endif
  ConsoleInit(0, 0x800);
  ConsoleSetWindow(0x10, 0x20, 0x240, 0x1A0, 0x10);
  ConsoleClear();
#ifdef PORT_AURORA
  fepor_boot_phase("console initialized");
#endif
  f1320[0] = 0;
  // "no name"
  strcpy(f1360, "\226\274\226\263\202\265");
#ifndef PORT_AURORA
  DebugPrint("%c%c%c%c%c%c\012", *(s8 *)0x80000000, *(s8 *)0x80000001, *(s8 *)0x80000002, *(s8 *)0x80000003, *(s8 *)0x80000004, *(s8 *)0x80000005);
#else
  const u8 *DISC_ID = OSPhysicalToCached(0);
  // rule: bytes the first six bytes of the cached disc header are the disc id
  DebugPrint("%c%c%c%c%c%c\012", DISC_ID[0], DISC_ID[1], DISC_ID[2], DISC_ID[3], DISC_ID[4], DISC_ID[5]);
#endif
  EXIGetType(0, 2, &EXI_DEVICE);
  SeedRnd(OSGetTick());
  SetVisualRnd(OSGetTick());
  ProcInit();
#ifdef PORT_AURORA
  fepor_boot_phase("process scheduler initialized");
#endif
  ProcInitGameCommands();
  ProcInitMenuCommands();
  FadesInit();
  FontsStart();
  Gfx2DInit(0U);
  Gfx2DSetDepthRanges(K_1, K_0_99, K_0_01, K_0);
  FontTouchCurrentFile();
#ifdef PORT_AURORA
  fepor_boot_phase("game services initialized");
#endif
  Gfx2DNothing();
  lbl_80375458 = 0;
  SoundInit(0U);
#ifdef PORT_AURORA
  fepor_start_retrace_thread("SoundThread", SoundThread);
#else
  OSCreateThread(lbl_802B9320, SoundThread, 0, stack0 + 0x1000, 0x1000, 0x10, 1);
  OSResumeThread(lbl_802B9320);
  OSYieldThread();
#endif
  AramInit(0);
  GameStart();
#ifdef PORT_AURORA
  fepor_boot_phase("initial game processes started");
#endif
  Gfx2DClearQueue();
  while (1) {
    while (((u8)lbl_80375450) != 0) {
#ifdef PORT_AURORA
      VIWaitForRetrace();
      if (!fepor_begin_game_frame()) {
        return;
      }
#else
      OSYieldThread();
#endif
    }
#ifdef PORT_AURORA
    if (!fepor_begin_game_frame()) {
      return;
    }
#endif
    if (lbl_80376554 & DISPLAY_DROP_NOW) {
      lbl_80376554 &= ~DISPLAY_DROP_NOW;
      CameraClearDrawLists(NULL);
#ifdef FEPOR_RUNTIME
    } else if (fepor_pace_hidden()) {
      // nothing of a skipped phase is drawn, only the fades go on, they count in their draw
      CameraClearDrawLists(NULL);
      ProcUpdatePriority(PROC_PRIORITY_5);
      ProcUpdatePriority(PROC_PRIORITY_AFTER);
      ProcUpdatePriority(PROC_PRIORITY_FADE);
#endif
    } else {
      PerfStartFrame();
      DemoBeforeRender();
      ProcUpdatePriority(PROC_PRIORITY_5);
      GXCacheReset();
      GXSetAlphaUpdate(0);
      PerfStartDraw3D();
      CameraDraw(NULL);
      PerfEndDraw3D();
      // the windows of the debug menu
      if (DEBUG_SHOW_TIMES != 0) {
        DebugDrawTimes(0x10, 0x188);
      }
      if (DEBUG_SHOW_GPU != 0) {
        DebugDrawGpuCounters(0x160, 0x10);
      }
      if (DEBUG_SHOW_SAFE_FRAME != 0) {
        DebugDrawSafeFrame();
      }
      if (DEBUG_SHOW_SOUNDS != 0) {
        DebugDrawSounds(0x100, 0x10);
      }
      if (DEBUG_SHOW_PROCESSES != 0) {
        ProcDrawAll(0x10, 0x10, 0xC);
      }
      if (DEBUG_SHOW_2D != 0) {
        DebugDrawQueue2D(0xB8, 0x188);
      }
      // the 2d layer
      PerfClearUser();
      CameraSetFlat(NULL);
      PerfStartDraw2D();
      Gfx2DDrawQueue();
      PerfEndDraw2D();
      CameraSetPerspective(NULL);
      ProcUpdatePriority(PROC_PRIORITY_AFTER);
      ProcUpdatePriority(PROC_PRIORITY_FADE);
      PerfStartAfter2D();
      PerfEndAfter2D();
      if (lbl_80376554 & DISPLAY_DROP_NEXT) {
        lbl_80376554 &= ~DISPLAY_DROP_NEXT;
        lbl_80376554 |= DISPLAY_DROP_NOW;
      }
    }
    PerfMarkFifo();
    PadUpdate();
    Gfx2DClearQueue();
    PerfStartGame();
    ProcUpdatePriority(PROC_PRIORITY_HIGH);
    ProcUpdatePriority(PROC_PRIORITY_DEFAULT);
    ProcUpdatePriority(PROC_PRIORITY_LOW);
#ifdef FEPOR_RUNTIME
    // another update for the same picture, in the order of a frame the original drops
    while (fepor_update_again()) {
      CameraClearDrawLists(NULL);
      if (fepor_update_fades()) {
        ProcUpdatePriority(PROC_PRIORITY_5);
        ProcUpdatePriority(PROC_PRIORITY_AFTER);
        ProcUpdatePriority(PROC_PRIORITY_FADE);
      }
      fepor_update_pad();
      Gfx2DClearQueue();
      ProcUpdatePriority(PROC_PRIORITY_HIGH);
      ProcUpdatePriority(PROC_PRIORITY_DEFAULT);
      ProcUpdatePriority(PROC_PRIORITY_LOW);
      GameCountTick();
    }
#endif
    PerfEndGame();
    PerfEndFrame();
    PerfReadFifo();
    GXSetAlphaUpdate(1);
    if (!(lbl_80376554 & DISPLAY_DROP_NOW)) {
      DemoDoneRender();
    }
    GameCountTick();
    GameCheckReset();
  }
}
#pragma pop
#pragma pop
