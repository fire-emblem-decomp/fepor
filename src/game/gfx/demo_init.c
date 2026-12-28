#include "m2c/m2c_prelude.h"
#ifdef PORT_AURORA
#include "game/port_boot.h"
#include "game/port_runtime.h"
#include "game/port_video.h"
#define GXCopyDisp fepor_copy_display
#endif
#include "game/port_wide.h"
#include "game/gfx/display_flags.h"
#include "game/gx_ids.h"
#include "game/proto/demo_init.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/arena.h"
// the sdk's DEMOInit.c, which shows the pictures, with the game's own handling of pictures that take too long. the names without
// an address are the sdk's
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
/* tu file DemoReInit */
#pragma push
#pragma cplusplus on
extern "C" {
#ifdef PORT_GAME_SDK
typedef struct _GXRenderModeObj {
  u32 viTVmode;
  u16 fbWidth;
  u16 efbHeight;
  u16 xfbHeight;
  u16 viXOrigin;
  u16 viYOrigin;
  u16 viWidth;
  u16 viHeight;
  u32 xFBmode;
  u8 field_rendering;
  u8 aa;
  u8 sample_pattern[12][2];
  u8 vfilter[7];
} GXRenderModeObj;

typedef struct {
  u8 pad[128];
} GXFifoObj;
#endif

extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXPal528IntDf;
#ifdef PORT_AURORA
#define GXEurgb60Hz480IntDf GXNtsc480IntDf
#else
extern GXRenderModeObj GXEurgb60Hz480IntDf;
#endif
extern GXRenderModeObj GXMpal480IntDf;

#ifdef PORT_GAME_SDK
void OSInit(void);
void DVDInit(void);
void VIInit(void);
void CARDInit(void);
u32 VIGetTvFormat(void);
void OSPanic(const char *file, int line, const char *msg, ...);
void OSReport(const char *msg, ...);
void GXAdjustForOverscan(GXRenderModeObj *rmin, GXRenderModeObj *rmout, u16 hor, u16 ver);
void *OSGetArenaLo(void);
void *OSGetArenaHi(void);
void OSSetArenaLo(void *);
void VIConfigure(GXRenderModeObj *);
GXFifoObj *GXInit(void *base, u32 size);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
u32 GXSetDispCopyYScale(f32 vscale);
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetCopyFilter(u8 aa, u8 sample_pattern[12][2], u8 vf, u8 vfilter[7]);
void GXSetPixelFmt(s32 pix_fmt, s32 z_fmt);
void GXCopyDisp(void *dest, u8 clear);
void GXSetDispCopyGamma(s32 gamma);
void VISetNextFrameBuffer(void *fb);
void VIFlush(void);
void VIWaitForRetrace(void);
void VISetBlack(s32 black);
u32 VIGetRetraceCount(void);
#endif

extern GXRenderModeObj lbl_8031C328;

#include "game/gfx/framebuffers.h"

extern void *lbl_803755E4;
#include "game/gfx/default_fifo.h"
extern GXRenderModeObj *lbl_803755EC;
extern u32 lbl_803755F0;
}

#define rmodeobj lbl_8031C328
#define rmode lbl_803755EC
#define DemoFrameBuffer1 lbl_803755D8
#define DemoFrameBuffer2 lbl_803755DC
#define DemoCurrentBuffer lbl_803755E0
#define DefaultFifo lbl_803755E4
#define DefaultFifoObj lbl_803755E8
#define allocatedFrameBufferSize lbl_803755F0
#ifdef __MWERKS__
#define OSRoundUp32B(x) (((u32)(x) + 31) & ~31)
#else
#define OSRoundUp32B(x) (((uptr)(x) + 31) & ~(uptr)31)
#endif

extern "C" {
static inline void __DEMOInitRenderMode(GXRenderModeObj *mode) {
  if (mode != NULL) {
    rmodeobj = *mode;
    rmode = &rmodeobj;
    return;
  }

  switch (VIGetTvFormat()) {
  case 0:
    rmode = &GXNtsc480IntDf;
    break;
  case 1:
    rmode = &GXPal528IntDf;
    break;
  case 5:
    rmode = &GXEurgb60Hz480IntDf;
    break;
  case 2:
    rmode = &GXMpal480IntDf;
    break;
  default:
    OSPanic("DEMOInit.c", 0xDE, "DEMOInit: invalid TV format\012");
    break;
  }

  GXAdjustForOverscan(rmode, &rmodeobj, 0, 16);
  rmode = &rmodeobj;
}

static inline void __DEMOInitMem(void) {
  void *arenaLo = OSGetArenaLo();
  OSGetArenaHi();
  u32 fbSize = ((u16)(rmode->fbWidth + 15) & 0xFFF0) * rmode->xfbHeight * 2;
  allocatedFrameBufferSize = fbSize;

  DemoFrameBuffer1 = (void *)OSRoundUp32B(arenaLo);
  DemoFrameBuffer2 = (void *)OSRoundUp32B((uptr)DemoFrameBuffer1 + fbSize);
  DemoCurrentBuffer = DemoFrameBuffer2;

  arenaLo = (void *)OSRoundUp32B((uptr)DemoFrameBuffer2 + fbSize);
  OSSetArenaLo(arenaLo);
}

static inline void __DEMOInitGX(void) {
  u16 xfbHeight;
  f32 yScale;

  GXSetViewport(0.0f, 0.0f, PORT_SCREEN_W(rmode->fbWidth), rmode->efbHeight, 0.0f, 1.0f);
  GXSetScissor(0, 0, PORT_SCREEN_W(rmode->fbWidth), rmode->efbHeight);

  yScale = GXGetYScaleFactor(rmode->efbHeight, rmode->xfbHeight);
  xfbHeight = GXSetDispCopyYScale(yScale);

  GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
  GXSetDispCopyDst(rmode->fbWidth, xfbHeight);
  GXSetCopyFilter(rmode->aa, rmode->sample_pattern, 1, rmode->vfilter);

  if (rmode->aa != 0) {
    GXSetPixelFmt(PORT_SDK_ENUM(GXPixelFmt, 2), PORT_SDK_ENUM(GXZFmt16, 0));
  } else {
    GXSetPixelFmt(PORT_SDK_ENUM(GXPixelFmt, 1), PORT_SDK_ENUM(GXZFmt16, 0));
  }

  GXCopyDisp(DemoCurrentBuffer, 1);
  GXSetDispCopyGamma(PORT_SDK_ENUM(GXGamma, 0));
}

static inline void __DEMOInitVI(void) {
  u32 nin;

  VISetNextFrameBuffer(DemoFrameBuffer1);
  DemoCurrentBuffer = DemoFrameBuffer2;
  VIFlush();
  VIWaitForRetrace();
  nin = rmode->viTVmode & 1;
  if (nin != 0) {
    VIWaitForRetrace();
  }
}

#ifdef PORT_GAME_SDK
GXFifoObj *GXGetCPUFifo(void);
void *GXGetFifoBase(GXFifoObj *);
u32 GXGetFifoSize(GXFifoObj *);
void GXAbortFrame(void);
void GXInitFifoBase(GXFifoObj *, void *, u32);
void GXSetCPUFifo(GXFifoObj *);
void GXSetGPFifo(GXFifoObj *);
#endif

#pragma push
#pragma force_active on
// the sdk's DEMOReInit: starts the graphics chip again after a hang, or with another kind of picture
void DemoReInit(GXRenderModeObj *mode) {
  GXFifoObj tmpobj;
  void *tmpFifo;
  GXFifoObj *realFifoObj;
  void *realFifoBase;
  u32 realFifoSize;

  tmpFifo = ArenaAlloc(64 * 1024, "", 0);

  realFifoObj = GXGetCPUFifo();
  realFifoBase = GXGetFifoBase(realFifoObj);
  realFifoSize = GXGetFifoSize(realFifoObj);

  GXAbortFrame();

  GXInitFifoBase(&tmpobj, tmpFifo, 64 * 1024);

  GXSetCPUFifo(&tmpobj);
  GXSetGPFifo(&tmpobj);

  __DEMOInitRenderMode(mode);

  DefaultFifoObj = GXInit(realFifoBase, realFifoSize);

  __DEMOInitGX();
  VIConfigure(rmode);
  __DEMOInitVI();
  ArenaFree((u8 *)tmpFifo);
}
#pragma pop
}
#pragma pop

#ifdef PORT_AURORA
extern "C" GXRenderModeObj fepor_unpack_render_mode(const u32 *WORDS) {
  GXRenderModeObj MODE = {};
  MODE.viTVmode = static_cast<VITVMode>(WORDS[0]);
  MODE.fbWidth = WORDS[1] >> 16;
  MODE.efbHeight = WORDS[1] & 0xFFFF;
  MODE.xfbHeight = WORDS[2] >> 16;
  MODE.viXOrigin = WORDS[2] & 0xFFFF;
  MODE.viYOrigin = WORDS[3] >> 16;
  MODE.viWidth = WORDS[3] & 0xFFFF;
  MODE.viHeight = WORDS[4] >> 16;
  MODE.xFBmode = static_cast<VIXFBMode>(WORDS[5]);
  MODE.field_rendering = WORDS[6] >> 24;
  MODE.aa = (WORDS[6] >> 16) & 0xFF;
  for (unsigned i = 0; i < 24; i++) {
    const unsigned OFFSET = 26 + i;
    MODE.sample_pattern[i / 2][i % 2] = (WORDS[OFFSET / 4] >> ((3 - OFFSET % 4) * 8)) & 0xFF;
  }
  for (unsigned i = 0; i < 7; i++) {
    const unsigned OFFSET = 50 + i;
    MODE.vfilter[i] = (WORDS[OFFSET / 4] >> ((3 - OFFSET % 4) * 8)) & 0xFF;
  }
  return MODE;
}

extern "C" void fepor_apply_packed_render_mode(const u32 *WORDS) {
  GXRenderModeObj MODE = fepor_unpack_render_mode(WORDS);
  DemoReInit(&MODE);
}
#endif

/* tu file DemoDiagnoseHang */
#pragma push
#ifdef PORT_GAME_SDK
void GXGetGPStatus(u8 *, u8 *, u8 *, u8 *, u8 *);
void GXReadXfRasMetric(u32 *, u32 *, u32 *, u32 *);
#endif

#pragma force_active on
// the sdk's __DEMODiagnoseHang: prints what the graphics chip hangs on, by which of its parts still move
void DemoDiagnoseHang(void) {
  u32 xfTop0, xfBot0, suRdy0, r0Rdy0;
  u32 xfTop1, xfBot1, suRdy1, r0Rdy1;
  u8 xfTopD, xfBotD;
  u32 suRdyD, r0RdyD;
#ifdef PORT_AURORA
  GXBool readIdle, cmdIdle;
  GXBool junk;
#else
  u8 readIdle, cmdIdle;
  u8 junk;
#endif

  GXReadXfRasMetric(&xfBot0, &xfTop0, &r0Rdy0, &suRdy0);
  GXReadXfRasMetric(&xfBot1, &xfTop1, &r0Rdy1, &suRdy1);

  xfTopD = (xfTop1 - xfTop0) == 0;
  xfBotD = (xfBot1 - xfBot0) == 0;
  suRdyD = (u8)((suRdy1 - suRdy0) != 0);
  r0RdyD = (u8)((r0Rdy1 - r0Rdy0) != 0);

  GXGetGPStatus(&junk, &junk, &readIdle, &cmdIdle, &junk);
  OSReport("GP status %d%d%d%d%d%d --> ", readIdle, cmdIdle, xfTopD, xfBotD, suRdyD, r0RdyD);

  if (xfBotD == 0 && suRdyD != 0) {
    OSReport("GP hang due to XF stall bug.\012");
  } else if (xfTopD == 0 && xfBotD != 0 && suRdyD != 0) {
    OSReport("GP hang due to unterminated primitive.\012");
  } else if (cmdIdle == 0 && xfTopD != 0 && xfBotD != 0 && suRdyD != 0) {
    OSReport("GP hang due to illegal instruction.\012");
  } else if (readIdle != 0 && cmdIdle != 0 && xfTopD != 0 && xfBotD != 0 && suRdyD != 0 && r0RdyD != 0) {
    OSReport("GP appears to be not hung (waiting for input).\012");
  } else {
    OSReport("GP is in unknown state.\012");
  }
}
#pragma pop

/* tu file DemoDoneRenderSafe */
#pragma push
// note: DemoDoneRenderSafe_strings is not game code; it only lays out the DEMOInit.c string pool so the literals land at ""+N
#pragma cplusplus on

/* string pool order of the real TU (DEMOInit.c): this helper only reproduces the literal offsets */
#pragma pool_strings on
extern "C" {
#pragma push
#pragma force_active off
void DemoDoneRenderSafe_strings(void) {
  OSReport("");
  OSReport("DEMOInit.c");
  OSReport("DEMOInit: invalid TV format\n");
  OSReport("GP status %d%d%d%d%d%d --> ");
  OSReport("GP hang due to XF stall bug.\n");
  OSReport("GP hang due to unterminated primitive.\n");
  OSReport("GP hang due to illegal instruction.\n");
  OSReport("GP appears to be not hung (waiting for input).\n");
  OSReport("GP is in unknown state.\n");
  OSReport("---------WARNING : ABORTING FRAME----------\n");
}
#pragma pop

#ifdef PORT_GAME_SDK
void GXSetColorUpdate(u8);
void GXSetDrawSync(u16);
u16 GXReadDrawSync(void);
#endif
void GXSetGPMetric(s32, s32);

extern u32 lbl_803755F8;
extern u32 lbl_803755FC;
extern u32 lbl_80376550;
extern u8 lbl_80375080;

#include "game/ppcwgpipe.h"
}
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

extern "C" {
static inline void DEMOReInit(GXRenderModeObj *mode) {
  GXFifoObj tmpobj;
  void *tmpFifo;
  GXFifoObj *realFifoObj;
  void *realFifoBase;
  u32 realFifoSize;

  tmpFifo = ArenaAlloc(64 * 1024, "", 0);

  realFifoObj = GXGetCPUFifo();
  realFifoBase = GXGetFifoBase(realFifoObj);
  realFifoSize = GXGetFifoSize(realFifoObj);

  GXAbortFrame();

  GXInitFifoBase(&tmpobj, tmpFifo, 64 * 1024);

  GXSetCPUFifo(&tmpobj);
  GXSetGPFifo(&tmpobj);

  __DEMOInitRenderMode(mode);

  DefaultFifoObj = GXInit(realFifoBase, realFifoSize);

  __DEMOInitGX();
  VIConfigure(rmode);
  __DEMOInitVI();
  ArenaFree((u8 *)tmpFifo);
}
}

#ifdef PORT_AURORA
static void write_gp_hang_metric(u8 ENABLE) {
  static const u8 ENABLE_LIST[] = {
    0x61, 0x24, 0x02, 0xC0, 0x04,
    0x61, 0x23, 0x00, 0x00, 0x20,
    0x10, 0x00, 0x00, 0x10, 0x06, 0x00, 0x08, 0x44, 0x00
  };
  static const u8 DISABLE_LIST[] = {
    0x61, 0x24, 0x00, 0x00, 0x00,
    0x61, 0x23, 0x00, 0x00, 0x00,
    0x10, 0x00, 0x00, 0x10, 0x06, 0x00, 0x00, 0x00, 0x00
  };
  GXCallDisplayList(ENABLE ? ENABLE_LIST : DISABLE_LIST, sizeof(ENABLE_LIST));
}
#endif

extern "C" {
static inline void DEMOSetGPHangMetric(u8 enable) {
  if (enable) {
#ifdef PORT_AURORA
    GXSetGPMetric(GX_PERF0_NONE, GX_PERF1_NONE);
    write_gp_hang_metric(enable);
#else
    GXSetGPMetric(0x23, 0x16);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x2402C004;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x23000020;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x1006;
    GXWGFifo.u32 = 0x84400;
#endif
  }
}

static inline void DEMOSwapBuffers(void) {
  PerfGpuDone();
  if (VIGetRetraceCount() != lbl_80376550 && !(lbl_80376554 & DISPLAY_NEVER_DROP)) {
    lbl_80376554 |= DISPLAY_DROP_NEXT;
  }
  VISetNextFrameBuffer(DemoCurrentBuffer);
  if (lbl_80375080 != 0) {
    VISetBlack(0);
    lbl_80375080 = 0;
  }
  VIFlush();
#ifdef PORT_AURORA
  fepor_present_frame();
#endif
  if (lbl_80376554 & DISPLAY_TWO_RETRACES) {
    if (!(lbl_80376554 & DISPLAY_DROP_NEXT)) {
      VIWaitForRetrace();
    }
    lbl_80376554 &= ~DISPLAY_DROP_NEXT;
  }
  VIWaitForRetrace();
  if ((uptr)DemoCurrentBuffer == (uptr)DemoFrameBuffer1) {
    DemoCurrentBuffer = DemoFrameBuffer2;
  } else {
    DemoCurrentBuffer = DemoFrameBuffer1;
  }
}
}

#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma force_active on
// ends a picture as DEMODoneRender does, but gives up waiting for the graphics chip after so many retraces and starts it again
void DemoDoneRenderSafe(void) {
#ifndef PORT_AURORA
  s32 abort = 0;
#endif

  GXCacheZMode(1, GX_LEQUAL, 1);
  GXSetColorUpdate(1);
  GXCopyDisp(DemoCurrentBuffer, 1);
#ifdef PORT_AURORA
  GXDrawDone();
#else
  GXSetDrawSync(0xB00B);

  lbl_803755F8 = 0;

  while (GXReadDrawSync() != 0xB00B && !abort) {
    if (lbl_803755F8 >= lbl_803755FC) {
      OSReport("---------WARNING : ABORTING FRAME----------\n");
      abort = 1;
      DemoDiagnoseHang();
      DEMOReInit(rmode);
      DEMOSetGPHangMetric(1);
    }
  }

#endif
  DEMOSwapBuffers();
}
#pragma pop
}
#pragma pop

/* tu file DemoRetraceCallback */
#pragma push
PORT_C_BEGIN
u32 GXGetOverflowCount(void);
extern u32 lbl_80375600;
extern s8 lbl_80375604;
extern u32 lbl_80375608;
extern s8 lbl_8037560C;
PORT_C_END

#pragma force_active on
// runs with every retrace: counts them for DemoDoneRenderSafe, and stops the game when the queue of commands stays full
void DemoRetraceCallback(void) {
#ifdef PORT_AURORA
  GXBool OVERHI;
  GXBool OTHER_STATUS;
#else
  u8 OVERHI;
  u8 OTHER_STATUS;
#endif
  u32 T;

  if (lbl_80375604 == 0) {
    lbl_80375600 = 0;
    lbl_80375604 = 1;
  }
  if (lbl_8037560C == 0) {
    lbl_80375608 = 0;
    lbl_8037560C = 1;
  }
  lbl_803755F8 += 1;
  GXGetGPStatus(&OVERHI, &OTHER_STATUS, &OTHER_STATUS, &OTHER_STATUS, &OTHER_STATUS);
  T = GXGetOverflowCount();
  if (OVERHI != 0 && T == lbl_80375608) {
    lbl_80375600++;
    if (lbl_80375600 >= ((u32)lbl_803755FC)) {
      OSReport("---------WARNING : HANG AT HIGH WATERMARK----------\012");
      DemoDiagnoseHang();
      OSPanic("DEMOInit.c", 0x325, "Halting program");
    }
  } else {
    lbl_80375608 = T;
    lbl_80375600 = 0;
  }
}
#pragma pop

/* tu file DemoEnableHangWorkaround */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
PORT_C_BEGIN
extern s32 lbl_803755F4;
PORT_C_END
#ifdef PORT_GAME_SDK
void *VISetPreRetraceCallback(void (*)(u32));
#endif

#pragma force_active on
// the sdk's DEMOEnableGPHangWorkaround: how many retraces a picture may take before the graphics chip counts as hung, 0 to wait
// for good
void DemoEnableHangWorkaround(u32 RETRACES) {
  if (RETRACES != 0) {
    lbl_803755F4 = 1;
    lbl_803755FC = RETRACES;
    VISetPreRetraceCallback((void (*)(u32))DemoRetraceCallback);
#ifdef PORT_AURORA
    DEMOSetGPHangMetric(1);
#else
    (*(void (*)(s32, s32))&(*(void (*)(s32, s32))&GXSetGPMetric))(0x23, 0x16);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x2402C004;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x23000020;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x1006;
    GXWGFifo.u32 = 0x84400;
#endif
  } else {
    lbl_803755F4 = 0;
    lbl_803755FC = 0;
#ifdef PORT_AURORA
    write_gp_hang_metric(0);
#else
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x24000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x23000000;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x1006;
    GXWGFifo.u32 = 0;
#endif
    VISetPreRetraceCallback(NULL);
  }
}
#pragma pop

/* tu file DemoGetCurrentBuffer */
#pragma push
#pragma force_active on
// the picture that is being drawn. there are two, the other one is on the screen
void *DemoGetCurrentBuffer(void) {
    return lbl_803755E0;
}
#pragma pop

/* tu file DemoGetRenderMode */
#pragma push
#pragma force_active on
// the size and kind of the picture
void *DemoGetRenderMode(void) {
    return lbl_803755EC;
}
#pragma pop

/* tu file DemoDoneRender */
#pragma push
#ifdef PORT_GAME_SDK
void GXDrawDone(void);
#endif

#pragma force_active on
// the sdk's DEMODoneRender: ends a picture, shows it with the next retrace and takes the other one to draw on
void DemoDoneRender(void) {
  if (lbl_803755F4 != 0) {
    DemoDoneRenderSafe();
    return;
  }
  GXCacheZMode(1, GX_LEQUAL, 1);
  GXSetColorUpdate(1);
  GXCopyDisp(((void *)lbl_803755E0), 1);
  GXDrawDone();
  PerfGpuDone();
  if (((u32)lbl_80376550) != VIGetRetraceCount() && !(lbl_80376554 & DISPLAY_NEVER_DROP)) {
    lbl_80376554 |= DISPLAY_DROP_NEXT;
  }
  VISetNextFrameBuffer(((void *)lbl_803755E0));
  if (((u8)lbl_80375080)) {
    VISetBlack(0);
    lbl_80375080 = 0;
  }
  VIFlush();
#ifdef PORT_AURORA
  fepor_present_frame();
#endif
  if (lbl_80376554 & DISPLAY_TWO_RETRACES) {
    if (!(lbl_80376554 & DISPLAY_DROP_NEXT)) {
      VIWaitForRetrace();
    }
    lbl_80376554 &= ~DISPLAY_DROP_NEXT;
  }
  VIWaitForRetrace();
  lbl_803755E0 = (((void *)lbl_803755E0) == ((void *)lbl_803755D8)) ? ((void *)lbl_803755DC) : ((void *)lbl_803755D8);
}
#pragma pop

/* tu file DemoBeforeRender */
#pragma push
PORT_C_BEGIN
void GXClearGPMetric(void);
PORT_C_END
void GXInvalidateTexAll(void);
#ifdef PORT_GAME_SDK
void GXInvalidateVtxCache(void);
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
u32 VIGetNextField(void);
#endif

typedef struct {
  u32 viTVmode;
  u16 fbWidth;
  u16 efbHeight;
  u16 xfbHeight;
  u16 viXOrigin;
  u16 viYOrigin;
  u16 viWidth;
  u16 viHeight;
  u32 xFBmode;
  u8 field_rendering;
} RMode;

#pragma force_active on
// the sdk's DEMOBeforeRender: starts a picture
void DemoBeforeRender(void) {
  RMode *R;
  u32 F;

  lbl_80376550 = VIGetRetraceCount();
  if (lbl_803755F4 != 0) {
    GXSetDrawSync(0xFEEB);
    GXClearGPMetric();
  }
  R = ((RMode *)lbl_803755EC);
  if (R->field_rendering != 0) {
    F = VIGetNextField();
    GXSetViewportJitter(0.0f, 0.0f, PORT_SCREEN_W(R->fbWidth), R->efbHeight, 0.0f, 1.0f, F);
  } else {
    GXSetViewport(0.0f, 0.0f, PORT_SCREEN_W(R->fbWidth), R->efbHeight, 0.0f, 1.0f);
  }
  GXInvalidateVtxCache();
  GXInvalidateTexAll();
}
#pragma pop

/* tu file DemoInit */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the sdk's DEMOInit: starts the console's parts, makes the two pictures, the first heap and the queue of commands
void DemoInit(GXRenderModeObj *mode) {
  OSInit();
  DVDInit();
#ifdef PORT_AURORA
  fepor_boot_phase("DVDInit done");
#endif
  VIInit();
#ifdef PORT_AURORA
  fepor_card_init("GFEP", "01");
#else
  CARDInit();
#endif
  __DEMOInitRenderMode(mode);
  __DEMOInitMem();
  ArenaInitialize();
  ArenaCreateLowHeap("Base", 0x533333);
  VIConfigure(rmode);
  DefaultFifo = ArenaAlloc(0x80000, "FIFO", 0x80000);
  DefaultFifoObj = GXInit(DefaultFifo, 0x80000);
  __DEMOInitGX();
  __DEMOInitVI();
}
#pragma pop
}
#pragma pop
