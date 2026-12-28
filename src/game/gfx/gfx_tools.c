#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_batch.h"
#include "game/port_interp.h"
#include "game/port_wide.h"
#include "game/proto/file_cache.h"
#include "game/gfx/auto_call_script.h"
#include "game/system/proc_record.h"
#include "game/port_fast_waits.h"
#ifndef __MWERKS__
#include "game/model/node_names.h"
#endif
#include "game/gfx/caption_band.h"
#include "game/game_new.h"
#ifdef PORT_GAME_SDK
#include <dolphin/gx/GXEnum.h>
#endif
#include "game/gfx/point_light_work.h"
#include "game/gfx/traject_work.h"
PORT_C_ENTRY void TrajectInit(TrajectProc *RING, void *MODEL, const char *FROM, const char *TO);
#include "game/gfx/auto_call_work.h"
#include "game/gfx/delayed_call_work.h"
#include "game/gfx/preload_work.h"
#include "game/gfx/frame_wait_any_key_work.h"
#include "game/proto/model_functions.h"
#include "game/proto/actor_move_afterimages.h"
#include "game/proto/proc.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/gx_cache.h"
#include "game/proto/arena.h"
#include "game/gfx/trail_names.h"
#include "game/gfx/screen_blur_work.h"
#include "game/gfx/scroll_arrow_record.h"
#include "game/gfx/scroll_bar.h"
#include "game/gfx/scroll_bar_vtbl.h"
#include "game/gfx/light_fog.h"
#include "game/map/map_grids.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/system/pad_record.h"
#pragma readonly_strings on
#pragma pool_strings on
#pragma force_active off
PORT_ALIGNED(4, PORT_SECTION(".sdata2") GXColor lbl_803773E0__raw) = {0x20, 0x20, 0xFF, 0xFF};
#define lbl_803773E0 lbl_803773E0__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") GXColor lbl_803773E4__raw) = {0x80, 0x80, 0x80, 0x00};
#define lbl_803773E4 lbl_803773E4__raw
PORT_SECTION(".sdata2") u32 lbl_803773E8__raw = 0x000000FF;
#define lbl_803773E8 (*(s32 (*))&lbl_803773E8__raw)
PORT_SECTION(".sdata2") u32 lbl_803773EC__raw = 0x000000FF;
#define lbl_803773EC (*(s32 (*))&lbl_803773EC__raw)
PORT_SECTION(".sdata2") u32 lbl_803773F0__raw = 0x000000FF;
#define lbl_803773F0 (*(s32 (*))&lbl_803773F0__raw)
PORT_SECTION(".sdata2") u32 lbl_803773F4__raw = 0x000000FF;
#define lbl_803773F4 (*(s32 (*))&lbl_803773F4__raw)
PORT_SECTION(".sdata2") u32 lbl_803773F8__raw = 0x000000FF;
#define lbl_803773F8 (*(s32 (*))&lbl_803773F8__raw)
PORT_SECTION(".sdata2") u32 lbl_803773FC__raw = 0x000000FF;
#define lbl_803773FC (*(s32 (*))&lbl_803773FC__raw)
PORT_SECTION(".sdata2") u32 lbl_80377400__raw = 0x000000FF;
#define lbl_80377400 (*(s32 (*))&lbl_80377400__raw)
PORT_SECTION(".sdata2") u32 lbl_80377404__raw = 0x000000FF;
#define lbl_80377404 (*(s32 (*))&lbl_80377404__raw)
PORT_SECTION(".sdata2") u32 lbl_80377408__raw = 0x000000FF;
#define lbl_80377408 (*(s32 (*))&lbl_80377408__raw)
PORT_SECTION(".sdata2") u32 lbl_8037740C__raw = 0x000000FF;
#define lbl_8037740C (*(s32 (*))&lbl_8037740C__raw)
static void tu_pool_strings(const char **P) {
  P[0] = "AutoProc";
  P[1] = "DelayProc";
  P[2] = "E_FrameWaitAnyKey";
  P[3] = "E_ScrollMenu";
  P[4] = "E_AssertFlash";
  P[5] = "E_TrajectEvaluate";
  P[6] = "E_TrajectProc";
  P[7] = "E_ScreenBlur";
  P[8] = "E_ScreenWave";
  P[9] = "E_PointLight";
  P[10] = "E_PreLoad";
  P[11] = "\0072\220\346\223\307\202\335\221\322\202\277\212\256\227\271(%s)\0071\012";
  P[12] = "";
  P[13] = "window/scrollbar.tpl";
  P[14] = "window/arrow.tpl";
  P[15] = "\0072\213O\220\325\203t\203\211\203O\202\311\212Y\223\226\202\267\202\351\203{\201[\203\223\202\252\202\240\202\350\202\334\202\271\202\361(%s,%s)\0071\012";
}
void AutoCallRun(void *arg0);
void DelayCallRun(void *arg0);
void DelayCallWait(void *arg0);
void FrameWaitAnyKeyInit(void *arg0);
void FrameWaitAnyKeyUpdate(void *arg0);

void TrajectEvaluateUpdate(TrajectEvaluateProc *arg0);
void TrajectKill(void *arg0);
void TrajectFade(u8 *arg0);
void ScreenBlurKill(void *arg0);
void ScreenBlurUpdate(ScreenBlurProc *p);
void PointLightKill(void *arg0);
void PointLightTick(PointLightProc *SELF);
PORT_C_ENTRY void PointLightUpdate(PointLightProc *SELF);
void PreLoadInit(char *arg0);
void PreLoadUpdate(void *arg0);

s32 ListBarFrameTop(void);
s32 ListBarFrameMiddle(void);
s32 ListBarFrameBottom(void);

/* tu file PreLoadOpen */
#pragma push
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif

// calls a function on every tick
PORT_SECTION(".data") ProcWord lbl_8028FA10[6] = {0x00002003, (ProcWord)"AutoProc", 0x0000100A, 0x0000201A, (ProcWord)&AutoCallRun, 0x00000000};
// calls a function after a while, also when it is ended early
PORT_SECTION(".data") ProcWord lbl_8028FA28[11] = {0x00002003, (ProcWord)"DelayProc", 0x00002004, (ProcWord)&DelayCallRun, 0x00001001, 0x0000100A, 0x0000200F, (ProcWord)&DelayCallWait, 0x0000100C, 0x00631001, 0x00000000};
// waits for a time or a button
PORT_SECTION(".data") ProcWord lbl_8028FA54[8] = {0x00002003, (ProcWord)"E_FrameWaitAnyKey", 0x0000100A, 0x0000200F, (ProcWord)&FrameWaitAnyKeyInit, 0x0000201A, (ProcWord)&FrameWaitAnyKeyUpdate, 0x00000000};
// follows a weapon for its trail
PORT_SECTION(".data") ProcWord lbl_8028FA74[6] = {0x00002003, (ProcWord)"E_TrajectEvaluate", 0x0000100A, 0x0000201A, (ProcWord)&TrajectEvaluateUpdate, 0x00000000};
// a trail. label 0 fades it out
PORT_SECTION(".data") ProcWord lbl_8028FA8C[9] = {0x00002003, (ProcWord)"E_TrajectProc", 0x00002004, (ProcWord)&TrajectKill, 0x0000100B, 0x00001001, 0x0000201A, (ProcWord)&TrajectFade, 0x00000000};
// blurs the screen
PORT_SECTION(".data") ProcWord lbl_8028FAB0[8] = {0x00002003, (ProcWord)"E_ScreenBlur", 0x00002004, (ProcWord)&ScreenBlurKill, 0x0000100A, 0x0000201A, (ProcWord)&ScreenBlurUpdate, 0x00000000};
// a point light
PORT_SECTION(".data") ProcWord lbl_8028FAD0[8] = {0x00002003, (ProcWord)"E_PointLight", 0x00002004, (ProcWord)&PointLightKill, 0x0000100A, 0x0000201A, (ProcWord)&PointLightTick, 0x00000000};
// loads a file ahead
PORT_SECTION(".data") ProcWord lbl_8028FAF0[8] = {0x00002003, (ProcWord)"E_PreLoad", 0x0000100A, 0x0000200F, (ProcWord)&PreLoadInit, 0x0000201A, (ProcWord)&PreLoadUpdate, 0x00000000};
PORT_SECTION(".data") const ScrollBarBaseTable lbl_8028FB10 = {
  {{NULL, NULL},
   {ListBarFrameTop, ListBarFrameMiddle, ListBarFrameBottom, ListBarSliderTop, ListBarSliderMiddle, ListBarSliderBottom},
   ListBarDestroy},
  NULL
};

#include "game/gxcolor.h"
PORT_SECTION(".sdata2") GXColor lbl_80377410 = {255, 255, 255, 255};

// unreferenced seeds that fix the .sdata2 literal order, the linker drops them
static void tu_seed_a(volatile f32 *F, volatile f64 *D, s32 I, u32 U) {
  *F = 2.0f;
  *F = 0.0f;
  *F = 256.0f;
  *F = -256.0f;
  *F = 0.00390625f;
  *D = (f64)I;
  *D = (f64)U;
}
static void tu_seed_b(volatile f32 *F, volatile f64 *D) {
  *F = 0.5f;
  *F = 1.0f;
  *F = 128.0f;
  *F = 10.0f;
  *F = 608.0f;
  *F = 448.0f;
  *F = 400.0f;
  *F = 100.0f;
  *F = 16.0f;
  *F = 8.0f;
  *F = 12.0f;
  *F = 30.0f;
  *F = 20.0f;
  *F = 3.0f;
  *D = 0.5;
  *F = 0.25f;
  *F = 0.001f;
  *F = -0.001f;
  *F = 180.0f;
  *F = 57.2957802f;
  *F = 360.0f;
}

#pragma force_active on
// loads a file ahead and calls ON_READY with the parent once it is there. the process waits 10800 ticks at most
void PreLoadOpen(const char *PATH, void *ON_READY, void *PARENT) {
  u8 *PROC;

  PROC = (u8 *)ProcStartBlocking(lbl_8028FAF0, (Proc802B0BB8 *)PARENT);
  ((PreloadProc *)PROC)->W.ON_READY = (void (*)(void *))ON_READY;
  strcpy((char *)(((PreloadProc *)PROC)->W.PATH), PATH);
}
#pragma pop

/* tu file PreLoadUpdate */
#pragma push
#pragma force_active on
void PreLoadUpdate(void *PROC) {
  if (((PreloadProc *)PROC)->W.TICKS++ > 10800 || CacheIsReady((char *)((PreloadProc *)PROC)->W.PATH)) {
    if (((PreloadProc *)PROC)->W.ON_READY != NULL) {
      ((PreloadProc *)PROC)->W.ON_READY(((Proc802B0BB8 *)PROC)->PARENT);
    }
    DebugPrint("\0072\220\346\223\307\202\335\221\322\202\277\212\256\227\271(%s)\0071\012", (u8 *)((PreloadProc *)PROC)->W.PATH);
    ProcWake((Proc802B0BB8 *)PROC);
  }
}
#pragma pop

/* tu file PreLoadInit */
#pragma push
#pragma force_active on
void PreLoadInit(char *PROC) {
    ((PreloadProc *)PROC)->W.TICKS = 0;
    CachePreload(((PreloadProc *)PROC)->W.PATH);
}
#pragma pop

/* tu file DebugFlagIsSet */
#pragma push
#pragma force_active on
// a debug switch, always off in this version
void *DebugFlagIsSet(s32 ARG0) {
    return 0;
}
#pragma pop

/* tu file PointLightClose */
#pragma push
#pragma force_active on
// a point light that stays goes out
void PointLightClose(void *LIGHT) {
    if (LIGHT != NULL) {
        ((PointLightProc *)LIGHT)->W.STEP = -1;
    }
}
#pragma pop

/* tu file PointLightMarkSlot */
#pragma push
#pragma force_active on
// notes that the slot of this light is in use
void PointLightMarkSlot(u8 *LIGHT, u8 *USED) {
  USED[(u8)((PointLightProc *)LIGHT)->W.SLOT] = 1;
}
#pragma pop

/* tu file PointLightOpen */
#pragma push
#include "game/vec3.h"

PORT_C_ENTRY void *LightGet(s32 INDEX);
PORT_C_BEGIN
void LightClear(Light80067370 *arg0);
PORT_C_END

static inline void place_light(Light80067370 *LIGHT, Vec PLACE) {
  LIGHT->POSITION.x = PLACE.x;
  LIGHT->POSITION.y = PLACE.y;
  LIGHT->POSITION.z = PLACE.z;
}

// the lights from 4 on are for these
static inline s32 free_slot(u8 *USED) {
  s32 i;
  for (i = 4; i < 8; i++) {
    if (USED[i] == 0) return i;
  }
  return -1;
}

#pragma force_active on
// a point light that comes on within 10 ticks and stays until PointLightClose. NULL when all four are in use
Proc802B0BB8 *PointLightOpen(Vec POSITION, GXColor COLOUR, uptr PARENT, f32 RADIUS) {
  u8 USED[8];
  s32 SLOT;
  PointLightProc *PROC;
  Vec PLACE;
  GXColor LIGHT_COLOUR;

  USED[0] = 0;
  USED[1] = 0;
  USED[2] = 0;
  USED[3] = 0;
  USED[4] = 0;
  USED[5] = 0;
  USED[6] = 0;
  USED[7] = 0;
  ProcForEachOfScript2(lbl_8028FAD0, (void (*)(Proc802B0BB8 *, sptr))(PointLightMarkSlot), (sptr)USED);
  SLOT = free_slot(USED);
  if (SLOT < 0) {
    return NULL;
  }
  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC = (PointLightProc *)ProcStart(lbl_8028FAD0, (Proc802B0BB8 *)PARENT);
  PROC->W.SLOT = SLOT;
  LIGHT_COLOUR = COLOUR;
  PLACE = POSITION;
  PROC->W.MODE = 1;
  PROC->W.POSITION.x = PLACE.x;
  PROC->W.POSITION.y = PLACE.y;
  PROC->W.POSITION.z = PLACE.z;
  PROC->W.RADIUS = RADIUS;
  PROC->W.COLOR.r = LIGHT_COLOUR.r;
  PROC->W.COLOR.g = LIGHT_COLOUR.g;
  PROC->W.COLOR.b = LIGHT_COLOUR.b;
  PROC->W.COLOR.a = LIGHT_COLOUR.a;
  PROC->W.ELAPSED = 0;
  PROC->W.STEP = 1;
  PROC->W.LIGHT = (Light80067370 *)LightGet(SLOT);
  LightClear(PROC->W.LIGHT);
  {
    Light80067370 *LIGHT = PROC->W.LIGHT;
    LIGHT->POSITION.x = PLACE.x;
    LIGHT->POSITION.y = PLACE.y;
    LIGHT->POSITION.z = PLACE.z;
  }
  PROC->W.LIGHT->RADIUS = RADIUS;
  PROC->W.DURATION = 10;
  return PROC_OF(PROC);
}
#pragma pop

/* tu file PointLightFlash */
#pragma push
#pragma force_active on
// a point light that flashes once, for 20 ticks
Proc802B0BB8 *PointLightFlash(Vec POSITION, GXColor COLOUR, uptr PARENT, f32 RADIUS) {
  u8 USED[8];
  s32 SLOT;
  PointLightProc *PROC;
  Vec PLACE;
  GXColor LIGHT_COLOUR;

  USED[0] = 0;
  USED[1] = 0;
  USED[2] = 0;
  USED[3] = 0;
  USED[4] = 0;
  USED[5] = 0;
  USED[6] = 0;
  USED[7] = 0;
  ProcForEachOfScript2(lbl_8028FAD0, (void (*)(Proc802B0BB8 *, sptr))(PointLightMarkSlot), (sptr)USED);
  SLOT = free_slot(USED);
  if (SLOT < 0) {
    return NULL;
  }
  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC = (PointLightProc *)ProcStart(lbl_8028FAD0, (Proc802B0BB8 *)PARENT);
  PROC->W.SLOT = SLOT;
  LIGHT_COLOUR = COLOUR;
  PLACE = POSITION;
  PROC->W.MODE = 0;
  PROC->W.POSITION.x = PLACE.x;
  PROC->W.POSITION.y = PLACE.y;
  PROC->W.POSITION.z = PLACE.z;
  PROC->W.RADIUS = RADIUS;
  PROC->W.COLOR.r = LIGHT_COLOUR.r;
  PROC->W.COLOR.g = LIGHT_COLOUR.g;
  PROC->W.COLOR.b = LIGHT_COLOUR.b;
  PROC->W.COLOR.a = LIGHT_COLOUR.a;
  PROC->W.ELAPSED = 0;
  PROC->W.STEP = 1;
  PROC->W.LIGHT = (Light80067370 *)LightGet(SLOT);
  LightClear(PROC->W.LIGHT);
  {
    Light80067370 *LIGHT = PROC->W.LIGHT;
    LIGHT->POSITION.x = PLACE.x;
    LIGHT->POSITION.y = PLACE.y;
    LIGHT->POSITION.z = PLACE.z;
  }
  PROC->W.LIGHT->RADIUS = RADIUS;
  PROC->W.DURATION = 0x14;
  return PROC_OF(PROC);
}
#pragma pop

/* tu file PointLightTick */
#pragma push
#pragma force_active on
void PointLightTick(PointLightProc *PROC) {
    PointLightUpdate(PROC);
}
#pragma pop

/* tu file PointLightKill */
#pragma push
#pragma force_active on
void PointLightKill(void *PROC) {
    LightClear(((PointLightProc *)PROC)->W.LIGHT);
}
#pragma pop

/* tu file PointLightUpdate */
#pragma push
typedef struct {
  u8 pad0[4];
  GXColor c;
} Tgt;

static inline void copy_colour(GXColor *TO, GXColor *FROM) { TO->r = FROM->r; TO->g = FROM->g; TO->b = FROM->b; TO->a = FROM->a; }
static inline f32 straight(f32 FROM, f32 TO, s32 TIME, s32 DURATION) { return FROM + TIME * (TO - FROM) / DURATION; }

#pragma force_active on
// a step of a point light: up and down again, or up and then down once STEP is turned round
PORT_C_ENTRY void PointLightUpdate(PointLightProc *PROC) {
  GXColor COLOUR = lbl_80377410;
  s32 HALF;
  s32 TIME;
  s32 AMOUNT;
  f32 STRENGTH;

  switch (PROC->W.MODE) {
  case 0:
    PROC->W.ELAPSED++;
    if (PROC->W.ELAPSED >= PROC->W.DURATION) {
      PROC->W.ELAPSED = PROC->W.DURATION;
      ProcWake((Proc802B0BB8 *)PROC);
    }
    TIME = PROC->W.ELAPSED;
    HALF = PROC->W.DURATION >> 1;
    TIME = TIME % PROC->W.DURATION;
    if (TIME < HALF) {
      STRENGTH = straight(0.0f, 256.0f, TIME, HALF);
    } else {
      STRENGTH = straight(256.0f, 0.0f, TIME - HALF, HALF);
    }
    AMOUNT = STRENGTH;
    COLOUR.r = straight(0.0f, PROC->W.COLOR.r, AMOUNT, 256);
    COLOUR.g = straight(0.0f, PROC->W.COLOR.g, AMOUNT, 256);
    COLOUR.b = straight(0.0f, PROC->W.COLOR.b, AMOUNT, 256);
    copy_colour((GXColor *)&PROC->W.LIGHT->DIFFUSE, &COLOUR);
    break;
  case 1:
    PROC->W.ELAPSED += (s8)(PROC)->W.STEP;
    if (PROC->W.ELAPSED <= 0) {
      PROC->W.ELAPSED = 0;
      ProcWake((Proc802B0BB8 *)PROC);
    }
    if (PROC->W.ELAPSED >= PROC->W.DURATION) {
      PROC->W.ELAPSED = PROC->W.DURATION;
    }
    COLOUR.r = straight(0.0f, PROC->W.COLOR.r, PROC->W.ELAPSED, PROC->W.DURATION);
    COLOUR.g = straight(0.0f, PROC->W.COLOR.g, PROC->W.ELAPSED, PROC->W.DURATION);
    COLOUR.b = straight(0.0f, PROC->W.COLOR.b, PROC->W.ELAPSED, PROC->W.DURATION);
    copy_colour((GXColor *)&PROC->W.LIGHT->DIFFUSE, &COLOUR);
    break;
  }
}
#pragma pop

/* tu file ScreenBlurClose */
#pragma push
#pragma force_active on
// the blur of the screen goes away
void ScreenBlurClose(void) {
  ScreenBlurProc *PROC = PROC_VIEW_OF(ScreenBlurProc, ProcFind(lbl_8028FAB0));
  if (PROC) {
    PROC->W.DIRECTION = -1;
  }
}
#pragma pop

/* tu file ScreenBlurUpdate */
#pragma push
PORT_C_BEGIN
void CameraAddDrawAt(sptr arg0, s32 arg1, void *arg2, sptr arg3);
PORT_C_END

// same body as EaseOut
static inline f32 slow_down(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME) {
  f32 LEFT = DURATION - TIME; f32 WAY = TO - FROM; f32 TOP = LEFT; f32 BOTTOM = DURATION; s32 i;
  for (i = 1; i < POWER; i++) { TOP *= LEFT; BOTTOM *= DURATION; }
  return FROM + (WAY - WAY * TOP / BOTTOM);
}
#pragma force_active on
// a step of the blur: it grows for 10 ticks, and shrinks once DIRECTION is turned round
void ScreenBlurUpdate(ScreenBlurProc *PROC) {
  extern void ScreenBlurDraw(ScreenBlurProc *p);
  CameraAddDrawAt(4, (s32)(4), ScreenBlurDraw, (sptr)PROC);
  PROC->W.ALPHA = slow_down(2, 0.0f, 128.0f, 10.0f, PROC->W.TICKS);
  PROC->W.TICKS += PROC->W.DIRECTION;
  if (PROC->W.TICKS > 0xA) {
    PROC->W.TICKS = 0xA;
  }
  if (PROC->W.TICKS < 0) {
    PROC->W.TICKS = 0;
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file ScreenBlurKill */
#pragma push
#pragma force_active on
void ScreenBlurKill(void *PROC) {
    ArenaFree((u8 *)((ScreenBlurProc *)PROC)->W.BUFFER);
    ((ScreenBlurProc *)PROC)->W.BUFFER = 0;
    ((ScreenBlurProc *)PROC)->W.BUFFER = 0;
}
#pragma pop

/* tu file ScreenBlurDraw */
#pragma push
PORT_C_ENTRY void CameraSetFlat(struct Cam80375590 *CAMERA);

PORT_C_BEGIN
void CameraSetPass(s32 arg0);
PORT_C_END
PORT_C_ENTRY void CameraRestore(struct Cam80375590 *CAMERA);
#ifdef PORT_GAME_SDK
typedef struct { u32 d[8]; } GXTexObj;
#endif
#include "game/ppcwgpipe.h"
#ifndef PORT_AURORA
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#endif
#ifdef PORT_GAME_SDK
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXCopyTex(void *, u8);
void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
void GXInitTexObjLOD(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32);
#endif
void GXInvalidateTexAll(void);
#ifdef PORT_GAME_SDK
void GXLoadTexObj(GXTexObj *, s32);
void GXPixModeSync(void);
void GXSetTexCopyDst(u16, u16, s32, u8);
void GXSetTexCopySrc(u16, u16, u16, u16);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
#endif

static inline void put_corner(f32 X, f32 Y, f32 Z, u8 ALPHA, f32 S, f32 T) {
  GXPosition3f32(X, Y, Z);
  GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
  GXTexCoord2f32(S, T);
}

#pragma force_active on
// draws the last picture over the new one, and keeps the result for the next time
void ScreenBlurDraw(ScreenBlurProc *PROC) {
  GXTexObj TEXTURE;
  void *PICTURE;
  s32 ALPHA;
  f32 Z = 0.0f;
  f32 ONE = 1.0f;
  f32 WIDTH = PORT_SCREEN_WF(608.0f);
  f32 HEIGHT = 448.0f;

  PICTURE = PROC->W.BUFFER;
  if (PICTURE == NULL) {
    return;
  }
  ALPHA = PROC->W.ALPHA;
  if (PICTURE == NULL) {
    return;
  }
  if (PROC->W.SKIP == 0 && ALPHA > 0) {
    CameraSetFlat(NULL);
    GXCacheNumChans(1);
    GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXCacheNumTevStages(1);
    GXCacheTevColorIn(0, 0xF, 0xF, 0xF, 8);
    GXCacheTevColorOp(0, 0, 0, 0, 1, 0);
    GXCacheTevAlphaIn(0, 7, 7, 7, 5);
    GXCacheTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXCacheNumTexGens(1);
    GXCacheTevOrder(0, 0, 0, 4);
    GXCacheTexCoordGen(0, 1, 4, 0x3C);
    GXInitTexObj(&TEXTURE, PICTURE, PORT_COPY_FIT(PICTURE, PORT_SCREEN_W(0x260), 0x1C0, 4), 0x1C0, PORT_SDK_ENUM(GXTexFmt, 4), PORT_SDK_ENUM(GXTexWrapMode, 0), PORT_SDK_ENUM(GXTexWrapMode, 0), 0);
    GXInitTexObjLOD(&TEXTURE, PORT_SDK_ENUM(GXTexFilter, 1), PORT_SDK_ENUM(GXTexFilter, 1), (0.0f), (0.0f), (0.0f), 0, 0, PORT_SDK_ENUM(GXAnisotropy, 0));
    GXLoadTexObj(&TEXTURE, PORT_SDK_ENUM(GXTexMapID, 0));
    GXCacheBlendMode(1, 4, 5, 7);
    GXCacheZMode(0, 3, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 9), PORT_SDK_ENUM(GXAttrType, 1));
    GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 0xB), PORT_SDK_ENUM(GXAttrType, 1));
    GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 0xD), PORT_SDK_ENUM(GXAttrType, 1));
    GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 9), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 4), 0);
    GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 0xB), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 5), 0);
    GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 0xD), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 4), 0);
    GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
    put_corner(Z, Z, Z, ALPHA, Z, Z);
    put_corner(WIDTH, Z, Z, ALPHA, ONE, Z);
    put_corner(WIDTH, HEIGHT, Z, ALPHA, ONE, ONE);
    put_corner(Z, HEIGHT, Z, ALPHA, Z, ONE);
    GX_BATCH_END();
    CameraSetPass(-1);
    CameraRestore(NULL);
  }
  GXSetTexCopySrc(0, 0, PORT_SCREEN_W(0x260), 0x1C0);
  GXSetTexCopyDst(PORT_COPY_WIDTH(FEPOR_COPY_BLUR, PICTURE, PORT_SCREEN_W(0x260), 0x1C0, 4), 0x1C0, PORT_SDK_ENUM(GXTexFmt, 4), 0);
  GXCopyTex(PICTURE, 0);
  GXPixModeSync();
  GXInvalidateTexAll();
  PROC->W.SKIP = 0;
}
#pragma pop

/* tu file TextBandDestroy */
#pragma push
#ifdef __MWERKS__
M2C_UNK __dl__FPv(void *);
#endif

#pragma force_active on
void *TextBandDestroy(void *OBJECT, s16 FREE) {
    if (OBJECT != NULL) {
        Caption80056BE0 *CAPTION = (Caption80056BE0 *)OBJECT;
        ArenaFree((u8 *)CAPTION->TEXT);
        CAPTION->TEXT = NULL;
        if (FREE > 0) {
            __dl__FPv(OBJECT);
        }
    }
    return OBJECT;
}
#pragma pop

/* tu file TextBandConstruct */
#pragma push
#pragma force_active on
// a line of text in the middle of a black band across the screen
PORT_C_ENTRY Caption80056BE0 *TextBandConstruct(Caption80056BE0 *CAPTION) {
  CAPTION->TEXT = (char *)ArenaAlloc(0x80, "", 0);
  CAPTION->X = (0.0f);
  CAPTION->Y = (400.0f);
  CAPTION->Z = (100.0f);
  CAPTION->ALPHA = 0xFF;
  CAPTION->STYLE = 0;
  CAPTION->HEIGHT = 0x30;
  *CAPTION->TEXT = 0;
  return CAPTION;
}
#pragma pop

/* tu file TextBandSetText */

#pragma push
#pragma force_active on
void TextBandSetText(void *CAPTION, void *TEXT) {
    if (TEXT != 0U) {
        strcpy(((Caption80056BE0 *)CAPTION)->TEXT, (const char *)TEXT);
    }
}
#pragma pop

/* tu file TextBandDraw */
#pragma push
PORT_C_BEGIN
void Gfx2DStateBegin(void);
void Gfx2DStateAlpha(u8 arg0);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 S);
void Gfx2DStateTexture(Gfx2DWords8 *arg0, u16 arg1);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 type);
void Gfx2DSetCorner1(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void Gfx2DSetCorner2(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
PORT_C_END
#ifdef __MWERKS__
void Gfx2DSetCornerColors(void *arg0, void *arg1, void *arg2, void *arg3);
#else
PORT_C_ENTRY void Gfx2DSetCornerColors(GXColor A, GXColor B, GXColor C, GXColor D);
#endif
PORT_C_BEGIN
void Gfx2DSetOtherCorners(void);
void Gfx2DEndDraw(void);
void Gfx2DSetColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
PORT_C_END
#ifdef __MWERKS__
// the native declaration lists the two scales before the format, which orders the constant loads
void TextQueueStyled(s16 arg0, s16 arg1, s32 arg2, u8 arg3, u8 arg4, f32 farg0, f32 farg1, const char *fmt, ...);
#else
PORT_C_BEGIN
void TextQueueStyled(s16 arg0, s16 arg1, s32 arg2, u8 arg3, u8 arg4, const char *fmt, f32 farg0, f32 farg1, ...);
PORT_C_END
#endif
PORT_C_BEGIN
void Gfx2DStateReset(void);
s32 TextHeight(char *, s32, f32);
s32 TextWidth(char *, s32, f32);
extern s32 lbl_8037A91C;
extern s32 lbl_8037A920;
extern s32 lbl_8037A924;
extern s32 lbl_8037A928;
extern s32 lbl_8037A92C;
extern s32 lbl_8037A930;
PORT_C_END

#pragma force_active on
// draws it. a third of the band fades out at its edge
void TextBandDraw(void *CAPTION) {
    s32 TOP0;
    s32 TOP1;
    s32 TOP2;
    s32 TOP3;
    s32 BOTTOM0;
    s32 BOTTOM1;
    s32 BOTTOM2;
    s32 BOTTOM3;
    s32 UP0;
    s32 UP1;
    s32 UP2;
    s32 UP3;
    s32 DOWN0;
    s32 DOWN1;
    s32 DOWN2;
    s32 DOWN3;
    s16 THIRD;
    s32 TWO_THIRDS;
    s32 TWO_THIRDS_2;
    s32 X;
    s8 *TEXT;
    s32 Y;
    u8 STYLE;

    Gfx2DStateBegin();
    Gfx2DStateAlpha(((Caption80056BE0 *)CAPTION)->ALPHA);
    Gfx2DStateTransform(0.0f, ((Caption80056BE0 *)CAPTION)->Y, (1.0f) + ((Caption80056BE0 *)CAPTION)->Z, (1.0f));
    Gfx2DStateTexture(0, 0x12);
    Gfx2DStateEnd();
    STYLE = ((Caption80056BE0 *)CAPTION)->STYLE;
    THIRD = (s16) (((Caption80056BE0 *)CAPTION)->HEIGHT / 3);
    switch ((s32) STYLE) {
    case CAPTION_FADES_BOTH_SIDES:
        Gfx2DBeginDraw(3U);
        Gfx2DSetCorner1(0.0f, (0.0f), (0.0f), (0.0f));
        Gfx2DSetCorner2(608.0f, (f32) THIRD, (0.0f), (0.0f));
        TOP3 = lbl_803773EC;
        TOP2 = lbl_803773E8;
        TOP1 = lbl_8037A920;
        TOP0 = lbl_8037A91C;
#ifdef __MWERKS__
        Gfx2DSetCornerColors(&TOP0, &TOP1, &TOP2, &TOP3);
#else
        Gfx2DSetCornerColors(port_gxcolor_from_word(TOP0), port_gxcolor_from_word(TOP1), port_gxcolor_from_word(TOP2), port_gxcolor_from_word(TOP3));
#endif
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        Gfx2DBeginDraw(1U);
        Gfx2DSetCorner1(0.0f, (f32) THIRD, (0.0f), (0.0f));
        TWO_THIRDS = THIRD + THIRD;
        Gfx2DSetCorner2(608.0f, (f32) TWO_THIRDS, (0.0f), (0.0f));
        Gfx2DSetColor(0, 0, 0, 0xFF);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        Gfx2DBeginDraw(3U);
        Gfx2DSetCorner1(0.0f, (f32) TWO_THIRDS, (0.0f), (0.0f));
        Gfx2DSetCorner2(608.0f, (f32) ((Caption80056BE0 *)CAPTION)->HEIGHT, (0.0f), (0.0f));
        BOTTOM3 = lbl_8037A928;
        BOTTOM2 = lbl_8037A924;
        BOTTOM1 = lbl_803773F4;
        BOTTOM0 = lbl_803773F0;
#ifdef __MWERKS__
        Gfx2DSetCornerColors(&BOTTOM0, &BOTTOM1, &BOTTOM2, &BOTTOM3);
#else
        Gfx2DSetCornerColors(port_gxcolor_from_word(BOTTOM0), port_gxcolor_from_word(BOTTOM1), port_gxcolor_from_word(BOTTOM2), port_gxcolor_from_word(BOTTOM3));
#endif
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        break;
    case CAPTION_FADES_UP:
        Gfx2DBeginDraw(3U);
        Gfx2DSetCorner1(0.0f, (0.0f), (0.0f), (0.0f));
        Gfx2DSetCorner2(608.0f, (f32) THIRD, (0.0f), (0.0f));
        UP3 = lbl_803773FC;
        UP2 = lbl_803773F8;
        UP1 = lbl_8037A930;
        UP0 = lbl_8037A92C;
#ifdef __MWERKS__
        Gfx2DSetCornerColors(&UP0, &UP1, &UP2, &UP3);
#else
        Gfx2DSetCornerColors(port_gxcolor_from_word(UP0), port_gxcolor_from_word(UP1), port_gxcolor_from_word(UP2), port_gxcolor_from_word(UP3));
#endif
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        Gfx2DBeginDraw(1U);
        Gfx2DSetCorner1(0.0f, (f32) THIRD, (0.0f), (0.0f));
        Gfx2DSetCorner2(608.0f, (f32) ((Caption80056BE0 *)CAPTION)->HEIGHT, (0.0f), (0.0f));
        Gfx2DSetColor(0, 0, 0, 0xFF);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        break;
    case CAPTION_FADES_DOWN:
        Gfx2DBeginDraw(1U);
        Gfx2DSetCorner1(0.0f, (0.0f), (0.0f), (0.0f));
        TWO_THIRDS_2 = THIRD + THIRD;
        Gfx2DSetCorner2(608.0f, (f32) TWO_THIRDS_2, (0.0f), (0.0f));
        Gfx2DSetColor(0, 0, 0, 0xFF);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        Gfx2DBeginDraw(3U);
        Gfx2DSetCorner1(0.0f, (f32) TWO_THIRDS_2, (0.0f), (0.0f));
        Gfx2DSetCorner2(608.0f, (f32) ((Caption80056BE0 *)CAPTION)->HEIGHT, (0.0f), (0.0f));
        DOWN3 = lbl_8037740C;
        DOWN2 = lbl_80377408;
        DOWN1 = lbl_80377404;
        DOWN0 = lbl_80377400;
#ifdef __MWERKS__
        Gfx2DSetCornerColors(&DOWN0, &DOWN1, &DOWN2, &DOWN3);
#else
        Gfx2DSetCornerColors(port_gxcolor_from_word(DOWN0), port_gxcolor_from_word(DOWN1), port_gxcolor_from_word(DOWN2), port_gxcolor_from_word(DOWN3));
#endif
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        break;
    }
    TEXT = (s8 *)((Caption80056BE0 *)CAPTION)->TEXT;
    if ((TEXT != NULL) && ((s8) *TEXT != 0)) {
        Gfx2DStateBegin();
        Gfx2DStateTransform(((Caption80056BE0 *)CAPTION)->X, ((Caption80056BE0 *)CAPTION)->Y, ((Caption80056BE0 *)CAPTION)->Z, (1.0f));
        Gfx2DStateTexture(0, 0x13);
        Gfx2DStateEnd();
        X = TextWidth(((Caption80056BE0 *)CAPTION)->TEXT, -1, (1.0f));
        Y = TextHeight(((Caption80056BE0 *)CAPTION)->TEXT, -1, (1.0f));
        X = (0x260 - X) / 2;
        Y = (((Caption80056BE0 *)CAPTION)->HEIGHT - (s32)Y) / 2;
#ifdef __MWERKS__
        TextQueueStyled(X, Y, 1, 1U, 0U, (1.0f), (0.0f), ((Caption80056BE0 *)CAPTION)->TEXT);
#else
        TextQueueStyled(X, Y, 1, 1U, 0U, ((Caption80056BE0 *)CAPTION)->TEXT, (1.0f), (0.0f));
#endif
    }
    Gfx2DStateReset();
}
#pragma pop

/* tu file ListBarDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off

#ifdef __MWERKS__
struct Bar800571A0 {
  void *TEXTURE;
  f32 X, Y, Z;
  s32 HEIGHT;
  s32 TOTAL;
  s32 VISIBLE;
  s32 POSITION;
  s32 PREVIOUS;
  Arrow80057BE4 *UP;
  Arrow80057BE4 *DOWN;
  virtual s32 v0();
  virtual s32 v1();
  virtual s32 v2();
  virtual s32 v3();
  virtual s32 v4();
  virtual s32 v5();
};
#define SCROLLBAR_INDEX(BAR, N) ((BAR)->v ## N())
#else
typedef TutorialScrollBar Bar800571A0;
#define SCROLLBAR_INDEX(BAR, N) ((BAR)->VT->INDEX[N]())
#endif

extern "C" {
#ifdef __MWERKS__
// the scroll bar draw passes its index as a byte
void Gfx2DStatePicture(void *arg0, u8 arg1, u16 arg2);
#else
void Gfx2DStatePicture(void *arg0, s32 arg1, u16 arg2);
#endif
void Gfx2DSetPiece(f32 x0, f32 y0, f32 x1, f32 y1, f32 w, f32 h);

#pragma push
#pragma force_active on
// draws a scroll bar: its frame in three pieces, the slider in one or three, and the two arrows. the six pieces are
// pictures of the texture, by the numbers in the table of the class
void ListBarDraw(Bar800571A0 *BAR) {
  s32 HEIGHT;
  s32 BOTTOM;
  s32 X;
  s32 Y;
  s32 LENGTH;
  s32 TOP;
  s32 OFFSET;
  Arrow80057BE4 *ARROW;

#ifndef __MWERKS__
  // the bar divides by TOTAL below, x64 traps on a zero divisor where the native divw does not
  if (BAR->TOTAL == 0) {
    return;
  }
#endif
  HEIGHT = BAR->HEIGHT;
  X = (s32)BAR->X;
  Y = (s32)BAR->Y;
  if (BAR->UP != NULL) {
    Y += 8;
    HEIGHT -= 0x10;
  }
  if (HEIGHT < 0x10) {
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, (1.0f) + BAR->Z, (1.0f));
  Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 3), 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), (8.0f));
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y + 8, (1.0f) + BAR->Z, (1.0f));
  Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 4), 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), HEIGHT - 0x10);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  BOTTOM = Y + HEIGHT;
  Gfx2DStateTransform(X, BOTTOM - 8, (1.0f) + BAR->Z, (1.0f));
  Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 5), 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), (8.0f));
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  {
    s32 TOTAL = BAR->TOTAL;
    OFFSET = (HEIGHT * BAR->POSITION) / TOTAL;
    LENGTH = (HEIGHT * BAR->VISIBLE) / TOTAL;
  }
  if (OFFSET + LENGTH > HEIGHT) {
    LENGTH = HEIGHT - LENGTH;
  }
  if (LENGTH < 0x10) {
    if (LENGTH <= 4) {
      LENGTH = 4;
    }
    Gfx2DStateBegin();
    Gfx2DStateTransform(X, Y + OFFSET, BAR->Z, (1.0f));
    Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 1), 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), LENGTH);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
  } else {
    Gfx2DStateBegin();
    TOP = Y + OFFSET;
    Gfx2DStateTransform(X, TOP, BAR->Z, (1.0f));
    Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 0), 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), (8.0f));
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateTransform(X, TOP + 8, BAR->Z, (1.0f));
    Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 1), 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), LENGTH - 0x10);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateTransform(X, LENGTH + TOP - 8, BAR->Z, (1.0f));
    Gfx2DStatePicture(BAR->TEXTURE, SCROLLBAR_INDEX(BAR, 2), 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(0.0f, (0.0f), (0.0f), (0.0f), (16.0f), (8.0f));
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
  }
  if (BAR->UP != NULL) {
    if (BAR->POSITION <= 0) {
      BAR->UP->SHOWN = 0;
    } else {
      BAR->UP->SHOWN = 1;
    }
    if (BAR->POSITION + BAR->VISIBLE >= BAR->TOTAL) {
      BAR->DOWN->SHOWN = 0;
    } else {
      BAR->DOWN->SHOWN = 1;
    }
    ARROW = BAR->UP;
    ARROW->X = X + 5;
    ARROW->Y = Y - 8;
    BAR->UP->Z = BAR->Z;
    SideArrowDraw(BAR->UP);
    ARROW = BAR->DOWN;
    ARROW->X = X + 5;
    ARROW->Y = BOTTOM + 8;
    BAR->DOWN->Z = BAR->Z;
    SideArrowDraw(BAR->DOWN);
    if (BAR->POSITION < BAR->PREVIOUS) {
      if (BAR->UP->JUMPS != 0) {
        BAR->UP->KICK = 0x1E;
      } else {
        BAR->UP->KICK = 1;
      }
    }
    if (BAR->POSITION > BAR->PREVIOUS) {
      if (BAR->DOWN->JUMPS != 0) {
        BAR->DOWN->KICK = 0x1E;
      } else {
        BAR->DOWN->KICK = 1;
      }
    }
  }
  BAR->PREVIOUS = BAR->POSITION;
}
#pragma pop
}
#pragma pop

#undef SCROLLBAR_INDEX

/* tu file ListBarSetArrows */
#pragma push
#ifdef __MWERKS__
void *__nw__FUl(s32 arg0);
#endif

static inline void delete_arrow(Arrow80057BE4 *ARROW) {
  if (ARROW) {
    TexturesRelease(ARROW->TEXTURE);
    (*(void (*)(void *arg0))&(*(void (*)(void *arg0))&__dl__FPv))(ARROW);
  }
}
static inline Arrow80057BE4 *new_arrow(s32 SIDE) {
  Arrow80057BE4 *ARROW = (Arrow80057BE4 *)__nw__FUl(sizeof(Arrow80057BE4));
  if (ARROW) {
    ARROW->SIDE = SIDE;
    ARROW->TICK = 0;
    ARROW->TEXTURE = TexturesLoad("window/arrow.tpl");
    ARROW->KICK = 0;
    ARROW->SHOWN = 1;
    ARROW->JUMPS = 1;
    ARROW->PERIOD = 0x30;
    ARROW->X = (0.0f);
    ARROW->Y = (0.0f);
    ARROW->Z = (0.0f);
    ARROW->SMALL = 0;
  }
  return ARROW;
}

#pragma force_active on
// gives a scroll bar its two arrows, or takes them away
PORT_C_ENTRY void ListBarSetArrows(TutorialScrollBar *BAR, u8 ENABLED) {
  if (BAR->UP) { delete_arrow(BAR->UP); BAR->UP = NULL; }
  if (BAR->DOWN) { delete_arrow(BAR->DOWN); BAR->DOWN = NULL; }
  if (ENABLED) {
    BAR->UP = new_arrow(STEP_UP);
    BAR->DOWN = new_arrow(STEP_DOWN);
    BAR->UP->SMALL = 1;
    BAR->DOWN->SMALL = 1;
    BAR->UP->JUMPS = 0;
    BAR->DOWN->JUMPS = 0;
  }
}
#pragma pop

/* tu file ListBarSetPosition */
#pragma push
#pragma force_active on
void ListBarSetPosition(TutorialScrollBar *BAR, s32 POSITION) {
  s32 LIMIT = BAR->TOTAL - BAR->VISIBLE;

  if (POSITION > LIMIT) {
    POSITION = LIMIT;
  }
  BAR->POSITION = POSITION;
}
#pragma pop

/* tu file ListBarSetVisible */
#pragma push
#pragma force_active on
// how many rows are in sight, at most all of them
void ListBarSetVisible(TutorialScrollBar *BAR, s32 VISIBLE) {
  if (VISIBLE > BAR->TOTAL) {
    VISIBLE = BAR->TOTAL;
  }
  BAR->VISIBLE = VISIBLE;
}
#pragma pop

/* tu file ListBarSetTotal */
#pragma push
#pragma force_active on
void ListBarSetTotal(TutorialScrollBar *BAR, s32 TOTAL) {
  BAR->TOTAL = TOTAL;
}
#pragma pop

/* tu file ListBarSetDepth */
#pragma push
#pragma force_active on
void ListBarSetDepth(TutorialScrollBar *BAR, f32 Z) {
  BAR->Z = Z;
}
#pragma pop

/* tu file ListBarSetPlace */
#pragma push
#pragma force_active on
void ListBarSetPlace(TutorialScrollBar *BAR, s32 X, s32 Y, s32 HEIGHT) {
  BAR->X = (f32) X;
  BAR->Y = (f32) Y;
  BAR->HEIGHT = HEIGHT;
}
#pragma pop

/* tu file ListBarDestroy */
#pragma push
#pragma force_active on
TutorialScrollBar *ListBarDestroy(TutorialScrollBar *BAR, s16 FREE) {
  Arrow80057BE4 *ARROW;

  if (BAR != NULL) {
    BAR->VT = &lbl_8028FB10.TABLE;
    TexturesRelease(BAR->TEXTURE);
    ARROW = BAR->UP;
    if (ARROW != NULL) {
      delete_arrow(ARROW);
    }
    ARROW = BAR->DOWN;
    if (ARROW != NULL) {
      delete_arrow(ARROW);
    }
    if (FREE > 0) {
      (*(void (*)(void *))&__dl__FPv)(BAR);
    }
  }
  return BAR;
}
#pragma pop

/* tu file ListBarConstruct */
#pragma push
#pragma force_active on
TutorialScrollBar *ListBarConstruct(TutorialScrollBar *BAR) {
  BAR->VT = &lbl_8028FB10.TABLE;
  BAR->TEXTURE = TexturesLoad("window/scrollbar.tpl");
  BAR->TOTAL = 0;
  BAR->VISIBLE = 0;
  BAR->POSITION = 0;
  BAR->PREVIOUS = 0;
  BAR->X = 0.0f;
  BAR->Y = 0.0f;
  BAR->Z = 0.0f;
  BAR->UP = NULL;
  BAR->DOWN = NULL;
  return BAR;
}
#pragma pop

/* tu file SideArrowDestroy */
#pragma push
#pragma force_active on
void *SideArrowDestroy(void *ARROW, s16 FREE) {
    if (ARROW != NULL) {
        TexturesRelease(((Arrow80057BE4 *)ARROW)->TEXTURE);
        if (FREE > 0) {
            __dl__FPv(ARROW);
        }
    }
    return ARROW;
}
#pragma pop

/* tu file SideArrowConstruct */
#pragma push
#pragma force_active on
// an arrow that points to a side of the screen (STEP_LEFT and the others)
Arrow80057BE4 *SideArrowConstruct(Arrow80057BE4 *ARROW, s32 SIDE) {
  ARROW->SIDE = SIDE;
  ARROW->TICK = 0;
  ARROW->TEXTURE = TexturesLoad("window/arrow.tpl");
  ARROW->KICK = 0;
  ARROW->SHOWN = 1;
  ARROW->JUMPS = 1;
  ARROW->PERIOD = 0x30;
  ARROW->X = (0.0f);
  ARROW->Y = (0.0f);
  ARROW->Z = (0.0f);
  ARROW->SMALL = 0;
  return ARROW;
}
#pragma pop

/* tu file SideArrowDraw */
#pragma push
#pragma use_lmw_stmw on
PORT_C_BEGIN
void Gfx2DSetRect(f32 a, f32 b, f32 c, f32 d);
void Gfx2DSetPicturePart(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void Gfx2DTurnPicture(void);
PORT_C_END

// same body as EaseOut
static inline f32 slow_down_2(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME) {
    f32 LEFT = DURATION - TIME;
    f32 WAY = TO - FROM;
    f32 TOP = LEFT;
    f32 BOTTOM = DURATION;
    s32 i;
    for (i = 1; i < POWER; i++) {
        TOP *= LEFT;
        BOTTOM *= DURATION;
    }
    return FROM + (WAY - WAY * TOP / BOTTOM);
}

#pragma force_active on
// draws an arrow, one of 12 pictures, turned to the side it points to
void SideArrowDraw(void *OBJECT) {
  Arrow80057BE4 *ARROW = (Arrow80057BE4 *)OBJECT;
    s32 FRAME;
    s32 WIDTH;
    s32 HEIGHT;
    s32 PICTURE;
    s32 X;
    s32 Y;
    s32 DISTANCE;
    f32 Z = 0.0f;
    f32 FRAMES = 12.0f;

    ARROW->TICK++;
    if (ARROW->KICK > 0) {
        ARROW->TICK++;
        ARROW->KICK--;
    }
    if (ARROW->TICK >= ARROW->PERIOD) {
        ARROW->TICK -= ARROW->PERIOD;
    }
    FRAME = Z + ((f32) ARROW->TICK * FRAMES) / (f32) ARROW->PERIOD;
    if (ARROW->SHOWN != 0) {
        WIDTH = 0x10;
        HEIGHT = 0x20;
        PICTURE = 0;
        if (ARROW->SMALL == 1) {
            PICTURE = 1;
            WIDTH /= 2;
            HEIGHT /= 2;
        }
        Gfx2DStateBegin();
        Gfx2DStateTransform(ARROW->X, ARROW->Y, ARROW->Z, (1.0f));
        // the definition's word index, the unit's mwcc declaration takes a byte for the scroll bar
        ((void (*)(void *, s32, u16))Gfx2DStatePicture)(ARROW->TEXTURE, PICTURE, 0x11);
        Gfx2DStateEnd();
        X = -WIDTH / 2;
        Y = -HEIGHT / 2;
        if (ARROW->JUMPS != 0) {
            // the push after a press, away from the list
            DISTANCE = slow_down_2(2, 0.0f, 10.0f, 30.0f, ARROW->KICK);
            switch (ARROW->SIDE) {
            case STEP_UP:
                X -= DISTANCE;
                break;
            case STEP_DOWN:
                X += DISTANCE;
                break;
            case STEP_LEFT:
                X -= DISTANCE;
                break;
            case STEP_RIGHT:
                X += DISTANCE;
                break;
            }
        }
        Gfx2DBeginDraw(2);
        switch (ARROW->SIDE) {
        case STEP_DOWN:
        case STEP_UP:
            Gfx2DSetRect(Y, X, HEIGHT, WIDTH);
            break;
        default:
            Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
            break;
        }
        Gfx2DSetPicturePart(FRAME * WIDTH, (0.0f), WIDTH, HEIGHT);
        Gfx2DSetOtherCorners();
        switch (ARROW->SIDE) {
        case STEP_DOWN:
            Gfx2DTurnPicture();
        case STEP_RIGHT:
            Gfx2DTurnPicture();
        case STEP_UP:
            Gfx2DTurnPicture();
            break;
        case STEP_LEFT:
            break;
        }
        Gfx2DEndDraw();
    }
}
#pragma pop

/* tu file SideArrowSetSmall */
#pragma push
#pragma force_active on
void SideArrowSetSmall(void *ARROW, s8 SMALL) {
    ((Arrow80057BE4 *)ARROW)->SMALL = SMALL;
}
#pragma pop

/* tu file SideArrowSetJumps */
#pragma push
#pragma force_active on
void SideArrowSetJumps(void *ARROW, s8 JUMPS) {
    ((Arrow80057BE4 *)ARROW)->JUMPS = JUMPS;
}
#pragma pop

/* tu file SideArrowSetShown */
#pragma push
#pragma force_active on
void SideArrowSetShown(void *ARROW, s8 SHOWN) {
    ((Arrow80057BE4 *)ARROW)->SHOWN = SHOWN;
}
#pragma pop

/* tu file SideArrowPress */
#pragma push
#pragma force_active on
// the arrow was pressed
void SideArrowPress(void *OBJECT) {
    Arrow80057BE4 *ARROW = (Arrow80057BE4 *)OBJECT;
    if (ARROW->JUMPS != 0) {
        ARROW->KICK = 0x1E;
        return;
    }
    ARROW->KICK = 1;
}
#pragma pop

/* tu file SideArrowSetDepth */
#pragma push
#pragma force_active on
void SideArrowSetDepth(void *ARROW, f32 Z) {
    ((Arrow80057BE4 *)ARROW)->Z = Z;
}
#pragma pop

/* tu file SideArrowSetPlace */
#pragma push
#pragma force_active on
void SideArrowSetPlace(void *OBJECT, s32 X, s32 Y) {
    Arrow80057BE4 *ARROW = (Arrow80057BE4 *)OBJECT;
    ARROW->X = (f32)X;
    ARROW->Y = (f32)Y;
}
#pragma pop

/* tu file TrajectEndAll */
#pragma push
#pragma force_active on
// ends every weapon trail
void TrajectEndAll(void) {
  ProcEndScript(lbl_8028FA8C);
}
#pragma pop

/* tu file TrajectOpen */
#pragma push
#ifdef __MWERKS__
s32 ActorFindJoint(void *arg0, sptr arg1);
#else
PORT_C_ENTRY s32 ActorFindJoint(u8 *MODEL, sptr NAME);
#endif

#pragma force_active on
// a trail in the air between two bones of a model, the ends of a weapon, for as long as the process lives
void *TrajectOpen(void *MODEL, sptr FROM, uptr TO, sptr PARENT) {
  extern void TrajectEndForModel(Proc802B0BB8 *arg0, sptr arg1);
  void *PROC;
  if (ActorFindJoint(PORT_CAST(u8 *, MODEL), FROM) < 0 || ActorFindJoint(PORT_CAST(u8 *, MODEL), TO) < 0) {
    DebugPrint("\0072\213O\220\325\203t\203\211\203O\202\311\212Y\223\226\202\267\202\351\203{\201[\203\223\202\252\202\240\202\350\202\334\202\271\202\361(%s,%s)\0071\012", FROM, TO);
    ConsoleSetHidden(0);
  }
  ProcForEachOfScript2(lbl_8028FA8C, (void (*)(Proc802B0BB8 *, sptr))(TrajectEndForModel), (sptr)MODEL);
  PROC = ProcStart(lbl_8028FA8C, (Proc802B0BB8 *)PARENT);
  TrajectInit((TrajectProc *)PROC, MODEL, (const char *)FROM, (const char *)TO);
  return PROC;
}
#pragma pop

/* tu file TrajectEndForModel */
#pragma push
#pragma force_active on
void TrajectEndForModel(Proc802B0BB8 *PROC, sptr MODEL) {
  if (PROC_VIEW_OF(TrajectProc, PROC)->W.MODEL == (struct GNode *)MODEL) {
    ProcEndScript(lbl_8028FA8C);
  }
}
#pragma pop

/* tu file TrajectKill */
#pragma push
#pragma force_active on
void TrajectKill(void *TRAIL) {
    if (((TrajectProc *)TRAIL)->W.FLAGS & 4) {
        ActorDeleteAfterimages((GNode *)((TrajectProc *)TRAIL)->W.MODEL);
    }
    ProcEnd((Proc802B0BB8 *)((TrajectProc *)TRAIL)->W.EVALUATOR);
    ArenaFree((u8 *)((TrajectProc *)TRAIL)->W.OUTPUT);
    ((TrajectProc *)TRAIL)->W.OUTPUT = 0;
    ArenaFree((u8 *)((TrajectProc *)TRAIL)->W.CONTROL);
    ((TrajectProc *)TRAIL)->W.CONTROL = 0;
}
#pragma pop

/* tu file TrajectFade */
#pragma push
// DIFF comes before R, which orders the stack slots of the conversions

// EaseOut's body with DIFF computed before R
static inline f32 slow_down_3(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME) {
  f32 WAY = TO - FROM;
  f32 LEFT = DURATION - TIME;
  f32 TOP = LEFT;
  f32 BOTTOM = DURATION;
  s32 i;
  for (i = 1; i < POWER; i++) {
    TOP *= LEFT;
    BOTTOM *= DURATION;
  }
  return FROM + (WAY - WAY * TOP / BOTTOM);
}

#pragma force_active on
// the trail is over: it fades within 20 ticks, and its older half goes
void TrajectFade(u8 *TRAIL) {
  s32 LENGTH;

  ((TrajectProc *)TRAIL)->W.FADE_TICKS++;
  if ((s32)((TrajectProc *)TRAIL)->W.FADE_TICKS >= 20) {
    ((TrajectProc *)TRAIL)->W.FADE_TICKS = 20;
    ProcWake((Proc802B0BB8 *)TRAIL);
  }
  ((TrajectProc *)TRAIL)->W.COLOR.a = slow_down_3(2, ((TrajectProc *)TRAIL)->W.START_COLOR.a, 0.0f, 20.0f, ((TrajectProc *)TRAIL)->W.FADE_TICKS);
  LENGTH = ((TrajectProc *)TRAIL)->W.COUNT * ((TrajectProc *)TRAIL)->W.SUBDIV;
  {
    f32 LENGTH_F = LENGTH;
    ((TrajectProc *)TRAIL)->W.SAMPLES = slow_down_3(2, LENGTH_F, LENGTH / 2, 20.0f, ((TrajectProc *)TRAIL)->W.FADE_TICKS);
  }
}
#pragma pop

/* tu file TrajectMakePoints */
#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
#include "game/gxcolor.h"
struct Col__42 {
  u8 r, g, b, a;
  Col__42 &operator=(const Col__42 &o) {
    r = o.r;
    g = o.g;
    b = o.b;
    a = o.a;
    return *this;
  }
};
typedef struct {
  Vec v[3];
  Col__42 c;
} Pt;

#ifdef PORT_GAME_SDK
static inline void OSInitFastCast(void) {
#ifdef __MWERKS__
  asm {
    li r3, 4
    oris r3, r3, 4
    mtspr GQR2, r3
    li r3, 5
    oris r3, r3, 5
    mtspr GQR3, r3
    li r3, 6
    oris r3, r3, 6
    mtspr GQR4, r3
    li r3, 7
    oris r3, r3, 7
    mtspr GQR5, r3
  }
#else
  port_gqr[2] = 0x00040004;
  port_gqr[3] = 0x00050005;
  port_gqr[4] = 0x00060006;
  port_gqr[5] = 0x00070007;
#endif
}
#else
#include "game/port_fastcast.h"
#endif

#ifdef PORT_GAME_SDK
static inline f32 __OSu8tof32(register u8 *in) {
  register f32 r;
#ifdef __MWERKS__
  asm { psq_l r, 0(in), 1, 2 }
#else
  r = port_psq_l1(in, 2);
#endif
  return r;
}

static inline u8 __OSf32tou8(register f32 inF) {
  register u8 out;
  u32 tmp;
  register u32 *tmpPtr = &tmp;
#ifdef __MWERKS__
  asm {
    psq_st inF, 0(tmpPtr), 0x1, 2
    lbz out, 0(tmpPtr)
  }
#else
  out = (u8)port_psq_st1(inF, 2);
#endif
  return out;
}
#endif

static inline GXColor with_alpha(GXColor COLOUR, u8 ALPHA) {
  COLOUR.a = ALPHA;
  return COLOUR;
}

static inline f32 straight_2(f32 FROM, f32 TO, f32 TIME, f32 DURATION) {
  return FROM + (TIME * (TO - FROM)) / DURATION;
}

#ifdef PORT_GAME_SDK
static inline void OSf32tou8(f32 *f, u8 *out) {
  *out = __OSf32tou8(*f);
}
#endif

static inline f32 straight_3(f32 FROM, f32 TO, s32 TIME, s32 DURATION) {
  return FROM + ((f32)TIME * (TO - FROM)) / (f32)DURATION;
}

// a point on the curve through four places of the weapon
static inline f32 curve(f32 BEFORE, f32 FROM, f32 TO, f32 AFTER, f32 h00, f32 h01, f32 h10, f32 h11) {
  return h00 * FROM + h01 * TO + h10 * (0.5 * (TO - BEFORE)) + h11 * (0.5 * (AFTER - FROM));
}

#pragma push
#pragma force_active on
// the points of a trail: SUBDIV of them between two places the weapon has been. it gets stronger toward the newest, and is
// strongest at a quarter of its width
void TrajectMakePoints(TrajectProc *TRAIL) {
  s32 i;
  Pt AROUND[4];
  u8 PART;
  s32 END;
  f32 ALPHA;

  OSInitFastCast();
  for (i = 0; i < TRAIL->W.COUNT; i++) {
    if (i > 0) {
      AROUND[0] = ((Pt *)TRAIL->W.CONTROL)[(TRAIL->W.CAPACITY + TRAIL->W.HEAD + i - 1) % TRAIL->W.CAPACITY];
    } else {
      AROUND[0] = ((Pt *)TRAIL->W.CONTROL)[(TRAIL->W.HEAD + i) % TRAIL->W.CAPACITY];
    }
    AROUND[1] = ((Pt *)TRAIL->W.CONTROL)[(TRAIL->W.HEAD + i) % TRAIL->W.CAPACITY];
    if (i < TRAIL->W.COUNT - 1) {
      AROUND[2] = ((Pt *)TRAIL->W.CONTROL)[(TRAIL->W.HEAD + i + 1) % TRAIL->W.CAPACITY];
    } else {
      AROUND[2] = AROUND[1];
    }
    if (i < TRAIL->W.COUNT - 2) {
      AROUND[3] = ((Pt *)TRAIL->W.CONTROL)[(TRAIL->W.HEAD + i + 2) % TRAIL->W.CAPACITY];
    } else {
      AROUND[3] = AROUND[2];
    }
    for (PART = 0; PART < TRAIL->W.SUBDIV; PART++) {
      f32 TIME = (1.0f + __OSu8tof32(&PART)) / __OSu8tof32(&TRAIL->W.SUBDIV);
      f32 h01 = (3.0f - 2.0f * TIME) * (TIME * TIME);
      f32 h00 = (1.0f + 2.0f * TIME) * ((TIME - 1.0f) * (TIME - 1.0f));
      f32 h10 = TIME * ((1.0f - TIME) * (1.0f - TIME));
      f32 h11 = TIME * ((TIME - 1.0f) * TIME);
      s32 OUT = PART + i * TRAIL->W.SUBDIV;
      for (END = 0; END < 2; END++) {
        ((Pt *)TRAIL->W.OUTPUT)[OUT].v[END].x = curve(AROUND[0].v[END].x, AROUND[1].v[END].x, AROUND[2].v[END].x, AROUND[3].v[END].x, h00, h01, h10, h11);
        ((Pt *)TRAIL->W.OUTPUT)[OUT].v[END].y = curve(AROUND[0].v[END].y, AROUND[1].v[END].y, AROUND[2].v[END].y, AROUND[3].v[END].y, h00, h01, h10, h11);
        ((Pt *)TRAIL->W.OUTPUT)[OUT].v[END].z = curve(AROUND[0].v[END].z, AROUND[1].v[END].z, AROUND[2].v[END].z, AROUND[3].v[END].z, h00, h01, h10, h11);
      }
    }
  }
  {
    s32 FIRST = TRAIL->W.COUNT * TRAIL->W.SUBDIV - TRAIL->W.SAMPLES;
    f32 NEWEST = (f32)(TRAIL->W.COLOR.a * 0x60 / 0xFF);
    for (i = 0; i < TRAIL->W.SAMPLES; i++) {
      s32 OUT = i + FIRST;
      ALPHA = straight_3(0.0f, NEWEST, i, TRAIL->W.SAMPLES - 1);
      OSf32tou8(&ALPHA, &((Pt *)TRAIL->W.OUTPUT)[OUT].c.r);
      ((Pt *)TRAIL->W.OUTPUT)[OUT].v[2].x = straight_2(((Pt *)TRAIL->W.OUTPUT)[OUT].v[0].x, ((Pt *)TRAIL->W.OUTPUT)[OUT].v[1].x, 0.25f, 1.0f);
      ((Pt *)TRAIL->W.OUTPUT)[OUT].v[2].y = straight_2(((Pt *)TRAIL->W.OUTPUT)[OUT].v[0].y, ((Pt *)TRAIL->W.OUTPUT)[OUT].v[1].y, 0.25f, 1.0f);
      ((Pt *)TRAIL->W.OUTPUT)[OUT].v[2].z = straight_2(((Pt *)TRAIL->W.OUTPUT)[OUT].v[0].z, ((Pt *)TRAIL->W.OUTPUT)[OUT].v[1].z, 0.25f, 1.0f);
    }
  }
  // the copies of the whole model behind it (TrajectSetAfterimages)
  if (TRAIL->W.FLAGS & 4) {
    ActorSetAfterimageColor((u8 *)TRAIL->W.MODEL, with_alpha(lbl_803773E4, TRAIL->W.COLOR.a / 2));
    ActorMoveAfterimages((GNode *)TRAIL->W.MODEL);
  }
}
#pragma pop
}
#pragma pop

/* tu file TrajectClose */
#pragma push
#pragma force_active on
// ends one trail, with its fade
void TrajectClose(void *TRAIL) {
  ProcGoto((Proc802B0BB8 *)TRAIL, 0);
}
#pragma pop

/* tu file TrajectSetAfterimages */
#pragma push
#pragma force_active on
// whether the trail comes with six copies of the model, one behind the other
void TrajectSetAfterimages(void *TRAIL, u8 ON) {
    if (ON != 0) {
        ActorSetAfterimages((sptr)((TrajectProc *)TRAIL)->W.MODEL, 6);
        ((TrajectProc *)TRAIL)->W.FLAGS = (u16) (((TrajectProc *)TRAIL)->W.FLAGS | 4);
        return;
    }
    ActorDeleteAfterimages((GNode *)((TrajectProc *)TRAIL)->W.MODEL);
    ((TrajectProc *)TRAIL)->W.FLAGS = (u16) (((TrajectProc *)TRAIL)->W.FLAGS & 0xFFFFFFFB);
}
#pragma pop

/* tu file TrajectSetColor */
#pragma push
static inline void copy_colour_2(GXColor *TO, const GXColor *FROM) {
  TO->r = FROM->r;
  TO->g = FROM->g;
  TO->b = FROM->b;
  TO->a = FROM->a;
}

#pragma force_active on
// the colour of a trail. a dark one covers what is behind it, any other is added to it
void TrajectSetColor(TrajectProc *TRAIL, GXColor COLOUR) {
  copy_colour_2(&TRAIL->W.COLOR, &COLOUR);
  copy_colour_2(&TRAIL->W.START_COLOR, &TRAIL->W.COLOR);
  if (COLOUR.r < 0x80 && COLOUR.g < 0x80 && COLOUR.b < 0x80) {
    TRAIL->W.FLAGS &= ~1;
    TRAIL->W.FLAGS |= 2;
    return;
  }
  TRAIL->W.FLAGS &= ~2;
  TRAIL->W.FLAGS |= 1;
}
#pragma pop

/* tu file TrajectInit */
#pragma push
#pragma use_lmw_stmw on

PORT_C_ENTRY void ActorGetJointPosition(struct GNode *MODEL, s32 INDEX, Vec *POSITION);

// the place the weapon has now joins the trail, and the oldest goes when there are ten
static inline void take_place(TrajectEvaluateProc *PROC) {
  extern void TrajectDraw(TrajectProc *t);
  TrajectProc *TRAIL;
  s32 *NEXT;
  Vec *POINT;
  s32 BONES[2];
  s32 i;

  TRAIL = PROC->W.TRAIL;
  if (TRAIL->W.FADE_TICKS == 0) {
    BONES[0] = ActorFindJoint(PORT_CAST(u8 *, TRAIL->W.MODEL), (sptr)TRAIL->W.FROM);
    BONES[1] = ActorFindJoint(PORT_CAST(u8 *, TRAIL->W.MODEL), (sptr)TRAIL->W.TO);
    if (BONES[0] >= 0 && BONES[1] >= 0) {
      POINT = TRAIL->W.CONTROL[(TRAIL->W.HEAD + TRAIL->W.COUNT) % TRAIL->W.CAPACITY].POSITIONS;
      if (TRAIL->W.COUNT == TRAIL->W.CAPACITY) {
        TRAIL->W.HEAD = (TRAIL->W.HEAD + 1) % TRAIL->W.CAPACITY;
      } else {
        TRAIL->W.COUNT = TRAIL->W.COUNT + 1;
      }
      NEXT = BONES;
      for (i = 0; i < 2; i++) {
        ActorGetJointPosition(TRAIL->W.MODEL, *NEXT, POINT);
        POINT += 1;
        NEXT += 1;
      }
      TRAIL->W.SAMPLES = TRAIL->W.COUNT * TRAIL->W.SUBDIV;
    }
  }
  TrajectMakePoints(PROC->W.TRAIL);
  CameraAddDrawAt(2, 3, TrajectDraw, (sptr)PROC->W.TRAIL);
}

static inline void set_colour(TrajectProc *TRAIL, GXColor COLOUR) {
  const GXColor *FROM = &COLOUR;
  u8 BLUE = COLOUR.b;
  TRAIL->W.COLOR.r = FROM->r;
  TRAIL->W.COLOR.g = COLOUR.g;
  TRAIL->W.COLOR.b = BLUE;
  TRAIL->W.COLOR.a = COLOUR.a;
  copy_colour_2(&TRAIL->W.START_COLOR, &TRAIL->W.COLOR);
  if (COLOUR.r < 0x80 && COLOUR.g < 0x80 && COLOUR.b < 0x80) {
    TRAIL->W.FLAGS &= ~1;
    TRAIL->W.FLAGS |= 2;
    return;
  }
  TRAIL->W.FLAGS &= ~2;
  TRAIL->W.FLAGS |= 1;
}

static inline void start_evaluator(TrajectEvaluateProc *PROC, TrajectProc *TRAIL) {
  PROC->W.TRAIL = TRAIL;
  take_place(PROC);
}

#pragma force_active on
PORT_C_ENTRY void TrajectInit(TrajectProc *TRAIL, void *MODEL, const char *FROM, const char *TO) {
  TRAIL->W.MODEL = (struct GNode *)MODEL;
  strcpy(TRAIL->W.FROM, FROM);
  strcpy(TRAIL->W.TO, TO);
  TRAIL->W.CAPACITY = 10;
  TRAIL->W.SUBDIV = 8;
  TRAIL->W.SAMPLES = 0;
  TRAIL->W.COUNT = 0;
  TRAIL->W.HEAD = 0;
  TRAIL->W.FADE_TICKS = 0;
  TRAIL->W.FLAGS = 1;
  TRAIL->W.CONTROL = (TrajectPoint *)ArenaAlloc(TRAIL->W.CAPACITY * 0x28, "", 0);
  TRAIL->W.OUTPUT = (TrajectPoint *)ArenaAlloc(TRAIL->W.CAPACITY * TRAIL->W.SUBDIV * 0x28, "", 0);
  set_colour(TRAIL, lbl_803773E0);
  TRAIL->W.EVALUATOR = (struct TrajectEvaluateProc *)ProcStart(lbl_8028FA74, (Proc802B0BB8 *)4);
  start_evaluator(TRAIL->W.EVALUATOR, TRAIL);
}
#pragma pop

/* tu file TrajectEvaluateUpdate */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// the tick handler of E_TrajectEvaluate
void TrajectEvaluateUpdate(TrajectEvaluateProc *PROC) {
  take_place(PROC);
}
#pragma pop

/* tu file TrajectDraw */
#pragma push
// each loop has a counter and a pointer of its own, their declaration order fixes the registers
#ifndef PORT_AURORA
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#endif
#include "game/mtx.h"

PORT_C_ENTRY Mtx *CameraGetView(void);

#ifdef PORT_GAME_SDK
void GXLoadPosMtxImm(Mtx *m, u32 id);
#endif

#pragma force_active on
// draws a trail as two strips, from its middle line out to each edge
void TrajectDraw(TrajectProc *TRAIL) {
  s32 i;
  s32 j;
  s32 FIRST;
  TrajectPoint *POINT;
  TrajectPoint *POINT_2;

  if (TRAIL->W.COUNT < 2) {
    return;
  }
  GXClearVtxDesc();
  GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 9), PORT_SDK_ENUM(GXAttrType, 1));
  GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 0xB), PORT_SDK_ENUM(GXAttrType, 1));
  GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 9), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 4), 0);
  GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 0xB), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 5), 0);
  if (TRAIL->W.FLAGS & 1) {
    GXCacheBlendMode(1, 4, 1, 0);
  } else {
    GXCacheBlendMode(1, 4, 5, 0);
  }
  GXCacheNumTevStages(1);
  GXCacheNumChans(1);
  GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXCacheTevOp(0, 4);
  GXCacheTevOrder(0, 0xFF, 0xFF, 4);
  GXCacheNumTexGens(0);
  GXCacheCullMode(0);
  GXLoadPosMtxImm(CameraGetView(), 0);
  GXCacheCurrentMtx(0);
  FIRST = TRAIL->W.COUNT * TRAIL->W.SUBDIV - TRAIL->W.SAMPLES;
  PORT_INTERP_TRAIL(TRAIL);
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, TRAIL->W.SAMPLES * 2);
  for (j = 0; j < TRAIL->W.SAMPLES; j++) {
    POINT = &TRAIL->W.OUTPUT[j + FIRST];
    GXPosition3f32(POINT->POSITIONS[2].x, POINT->POSITIONS[2].y, POINT->POSITIONS[2].z);
    GXColor4u8(TRAIL->W.COLOR.r, TRAIL->W.COLOR.g, TRAIL->W.COLOR.b, POINT->COLOR.r);
    GXPosition3f32(POINT->POSITIONS[1].x, POINT->POSITIONS[1].y, POINT->POSITIONS[1].z);
    GXColor4u8(TRAIL->W.COLOR.r, TRAIL->W.COLOR.g, TRAIL->W.COLOR.b, 0);
  }
  GX_BATCH_END();
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, TRAIL->W.SAMPLES * 2);
  for (i = 0; i < TRAIL->W.SAMPLES; i++) {
    POINT_2 = &TRAIL->W.OUTPUT[i + FIRST];
    GXPosition3f32(POINT_2->POSITIONS[0].x, POINT_2->POSITIONS[0].y, POINT_2->POSITIONS[0].z);
    GXColor4u8(TRAIL->W.COLOR.r, TRAIL->W.COLOR.g, TRAIL->W.COLOR.b, 0);
    GXPosition3f32(POINT_2->POSITIONS[2].x, POINT_2->POSITIONS[2].y, POINT_2->POSITIONS[2].z);
    GXColor4u8(TRAIL->W.COLOR.r, TRAIL->W.COLOR.g, TRAIL->W.COLOR.b, POINT_2->COLOR.r);
  }
  GX_BATCH_END();
  CameraSetPass(-1);
}
#pragma pop

/* tu file FrameWaitAnyKeyOpen */
#pragma push
#pragma force_active on
// waits TICKS, or until a button is pressed
PORT_C_ENTRY void FrameWaitAnyKeyOpen(Proc802B0BB8 *PARENT, s16 TICKS) {
  PROC_VIEW_OF(FrameWaitAnyKeyProc, ProcStartBlocking(lbl_8028FA54, PARENT))->W.LIMIT = PORT_HOLD_TICKS(TICKS);
}
#pragma pop

/* tu file FrameWaitAnyKeyUpdate */
#pragma push
#pragma force_active on
void FrameWaitAnyKeyUpdate(void *PROC) {
    s32 HELD;

    HELD = PLAYER_PAD->held;
    if (HELD & (PLAYER_PAD->prev ^ HELD) & 0x1F70) {
        ProcWake((Proc802B0BB8 *)PROC);
        return;
    }
    ((FrameWaitAnyKeyProc *)PROC)->W.ELAPSED = (s16) (((FrameWaitAnyKeyProc *)PROC)->W.ELAPSED + 1);
    if ((s16) ((FrameWaitAnyKeyProc *)PROC)->W.ELAPSED == (s16) ((FrameWaitAnyKeyProc *)PROC)->W.LIMIT) {
        ProcWake((Proc802B0BB8 *)PROC);
    }
}
#pragma pop

/* tu file FrameWaitAnyKeyInit */
#pragma push
#pragma force_active on
void FrameWaitAnyKeyInit(void *PROC) {
    ((FrameWaitAnyKeyProc *)PROC)->W.ELAPSED = 0;
}
#pragma pop

/* tu file DelayCallAndWait */
#pragma push
#pragma force_active on
// calls a function after TICKS. the parent waits for it
void *DelayCallAndWait(void *CALL, void *ARG, s32 TICKS, void *PARENT) {
  u8 *PROC;

  PROC = (unsigned char *)ProcStartBlocking(lbl_8028FA28, (Proc802B0BB8 *)PARENT);
  ((DelayedCallProc *)PROC)->W.CALL = (void (*)(void *))CALL;
  ((DelayedCallProc *)PROC)->W.ARG = ARG;
  ((DelayedCallProc *)PROC)->W.TICKS = TICKS;
  return PROC;
}
#pragma pop

/* tu file DelayCall */
#pragma push
#pragma force_active on
// calls a function after TICKS. the parent goes on meanwhile
void DelayCall(void *CALL, void *ARG, s32 TICKS, uptr PARENT) {
  void *PROC;

  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC = ProcStart(lbl_8028FA28, (Proc802B0BB8 *)PARENT);
  ((DelayedCallProc *)PROC)->W.CALL = (void (*)(void *))CALL;
  ((DelayedCallProc *)PROC)->W.ARG = ARG;
  ((DelayedCallProc *)PROC)->W.TICKS = TICKS;
}
#pragma pop

/* tu file DelayCallRun */
#pragma push
#pragma force_active on
void DelayCallRun(void *PROC) {
    ((DelayedCallProc *)PROC)->W.CALL(((DelayedCallProc *)PROC)->W.ARG);
}
#pragma pop

/* tu file DelayCallWait */
#pragma push
#pragma force_active on
void DelayCallWait(void *PROC) {
  ((DelayedCallProc *)PROC)->W.TICKS = (s32) (((DelayedCallProc *)PROC)->W.TICKS - 1);
  if ((s32) ((DelayedCallProc *)PROC)->W.TICKS <= 0) {
    ProcGoto((Proc802B0BB8 *)PROC, 0x63);
  }
}
#pragma pop

/* tu file AutoCall */
#pragma push
#pragma force_active on
// calls a function with the parent on every tick
void *AutoCall(void *CALL, sptr PARENT) {
  AutoCallProc *PROC = PROC_VIEW_OF(AutoCallProc, ProcStart(lbl_8028FA10, (Proc802B0BB8 *)PARENT));
  PROC->W.CALL = (void (*)(Proc802B0BB8 *))CALL;
  return PROC;
}

#ifndef __MWERKS__
// typed entry for hosted callers that pass a process and a draw callback
AutoCallProc *port_start_auto_call(Proc802B0BB8 *PARENT, void (*CALL)(Proc802B0BB8 *)) {
  return (AutoCallProc *)AutoCall((void *)CALL, (sptr)PARENT);
}
#endif
#pragma pop

/* tu file AutoCallRun */
#pragma push
#pragma force_active on
// calls the function each tick with the parent process
void AutoCallRun(void *PROC) {
    ((AutoCallProc *)PROC)->W.CALL(((Proc802B0BB8 *)PROC)->PARENT);
}
#pragma pop

/* tu file Gfx2DDrawNumber */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// draws a number with pictures of the ten digits that lie side by side in a texture. X is where its last digit goes, or its
// first with FROM_LEFT. returns how many digits it has
s32 Gfx2DDrawNumber(s32 X, s32 Y, s32 PICTURE_X, s32 PICTURE_Y, s32 WIDTH, s32 HEIGHT, s32 STEP, s32 NUMBER, s32 FROM_LEFT) {
    s32 LEFT;
    s32 DIGITS;
    s32 OFFSET;

    if (NUMBER == 0) {
        Gfx2DBeginDraw(1);
        Gfx2DSetPiece(X, Y, PICTURE_X, PICTURE_Y, WIDTH, HEIGHT);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        return 1;
    }
    LEFT = NUMBER;
    DIGITS = 0;
    OFFSET = 0;
    while (LEFT != 0) {
        DIGITS++;
        LEFT /= 10;
    }
    if (FROM_LEFT == 1) {
        OFFSET += STEP * (DIGITS - 1);
    }
    while (NUMBER != 0) {
        Gfx2DBeginDraw(1);
        Gfx2DSetPiece(X + OFFSET, Y, PICTURE_X + WIDTH * (NUMBER % 10), PICTURE_Y, WIDTH, HEIGHT);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        OFFSET -= STEP;
        NUMBER /= 10;
    }
    return DIGITS;
}
#pragma pop

/* tu file AngleBetween */
#pragma push
#ifdef PORT_GAME_SDK
f64 atan(f64);
#endif

#pragma opt_common_subs off
#pragma force_active on
// the angle from one point to another, in degrees
f32 AngleBetween(f32 X0, f32 Y0, f32 X1, f32 Y1) {
  f32 DX = X1 - X0;
  f32 DY = Y1 - Y0;
  f32 ANGLE;

  if (DX < (0.00100000005f) && DX > (-0.00100000005f)) {
    if (DY > (0.0f)) {
      return (0.0f);
    }
    return (180.0f);
  }
  ANGLE = (57.2957802f) * (f32)atan(DX / DY);
  if (DY < (0.0f)) {
    ANGLE += (180.0f);
  }
  ANGLE -= (360.0f) * (f32)(s32)(ANGLE / (360.0f));
  return ANGLE;
}
#pragma pop

/* tu file SplineBetween */
#pragma push
#pragma fp_contract on

// a point on the curve between two places, which also goes by the ones before and after them (a hermite spline)
#pragma force_active on
f32 SplineBetween(f32 BEFORE, f32 FROM, f32 TO, f32 AFTER, f32 TIME) {
  f32 H00 = (1.0f + 2.0f * TIME) * ((TIME - 1.0f) * (TIME - 1.0f));
  f32 H01 = (3.0f - 2.0f * TIME) * (TIME * TIME);
  return H00 * FROM + H01 * TO + TIME * ((1.0f - TIME) * (1.0f - TIME)) * (0.5 * (TO - BEFORE)) + TIME * ((TIME - 1.0f) * TIME) * (0.5 * (AFTER - FROM));
}
#pragma pop

/* tu file GfxDrawAlphaOutline */
#pragma push
#pragma use_lmw_stmw on

#ifndef PORT_AURORA
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#endif

#ifdef PORT_GAME_SDK
void GXLoadTexMtxImm(Mtx m, u32 id, s32 type);
void PSMTXIdentity(Mtx m);
#endif

// the shadow image is GX_TF_Z8, aurora decodes no z texture formats, so the host reads the same bytes as I8
#ifdef PORT_AURORA
#define SHADOW_TEX_FORMAT GX_TF_I8
#else
#define SHADOW_TEX_FORMAT PORT_SDK_ENUM(GXTexFmt, 0x11)
#endif

#pragma force_active on
// draws a dark line wherever the picture that GfxCopyAlpha took changes from one pixel to the next: it is compared with
// itself, moved by half of LINE pixels. STRENGTH has the strength in each corner
void GfxDrawAlphaOutline(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LINE, sptr STRENGTH, void *MASK, f32 z) {
  GXTexObj TEXTURE;
  Mtx SHIFT_X;
  Mtx SHIFT_Y;
  f32 half;
  f32 Z = 0.0f;
  f32 ONE = 1.0f;

  GfxFillAlpha(X, Y, WIDTH, HEIGHT, (GXColor *)STRENGTH);
  GXInitTexObj(&TEXTURE, MASK, WIDTH, HEIGHT, SHADOW_TEX_FORMAT, PORT_SDK_ENUM(GXTexWrapMode, 0), PORT_SDK_ENUM(GXTexWrapMode, 0), 0);
  GXInitTexObjLOD(&TEXTURE, PORT_SDK_ENUM(GXTexFilter, 1), PORT_SDK_ENUM(GXTexFilter, 1), (0.0f), (0.0f), (0.0f), 0, 0, PORT_SDK_ENUM(GXAnisotropy, 0));
  GXLoadTexObj(&TEXTURE, PORT_SDK_ENUM(GXTexMapID, 0));
  GXLoadTexObj(&TEXTURE, PORT_SDK_ENUM(GXTexMapID, 1));
  PSMTXIdentity(SHIFT_X);
  half = (0.5f) * LINE;
  SHIFT_X[0][3] = half / WIDTH;
  PSMTXIdentity(SHIFT_Y);
  SHIFT_Y[1][3] = half / HEIGHT;
  GXCacheNumTexGens(2);
  GXCacheNumTevStages(2);
  GXCacheNumChans(1);
  GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXCacheTevOrder(0, 0, 0, 4);
  GXCacheTevColorIn(0, 0xF, 0xF, 0xF, 0xF);
  GXCacheTevColorOp(0, 0, 0, 0, 1, 0);
  GXCacheTevAlphaIn(0, 4, 7, 7, 7);
  GXCacheTevAlphaOp(0, 0, 0, 0, 0, 0);
  GXCacheTevOrder(1, 1, 1, 0xFF);
  GXCacheTevColorIn(1, 0xF, 0xF, 0xF, 0);
  GXCacheTevColorOp(1, 0, 0, 0, 1, 0);
  GXCacheTevAlphaIn(1, 4, 7, 7, 0);
  GXCacheTevAlphaOp(1, 1, 0, 0, 0, 0);
  GXLoadTexMtxImm(SHIFT_X, 0x1E, PORT_SDK_ENUM(GXTexMtxType, 1));
  GXLoadTexMtxImm(SHIFT_Y, 0x21, PORT_SDK_ENUM(GXTexMtxType, 1));
  GXClearVtxDesc();
  GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 9), PORT_SDK_ENUM(GXAttrType, 1));
  GXSetVtxDesc(PORT_SDK_ENUM(GXAttr, 0xD), PORT_SDK_ENUM(GXAttrType, 1));
  GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 9), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 4), 0);
  GXSetVtxAttrFmt(PORT_SDK_ENUM(GXVtxFmt, 0), PORT_SDK_ENUM(GXAttr, 0xD), PORT_SDK_ENUM(GXCompCnt, 1), PORT_SDK_ENUM(GXCompType, 4), 0);
  GXCacheTexCoordGen(0, 1, 4, 0x1E);
  GXCacheTexCoordGen(1, 1, 4, 0x21);
  GXCacheAlphaCompare(6, 1, 0, 3, 0xFF);
  GXCacheZMode(0, 3, 0);
  GXCacheBlendMode(1, 6, 7, 0);
  GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
  GXPosition3f32(X, Y, z);
  GXTexCoord2f32(Z, Z);
  GXPosition3f32(X + WIDTH, Y, z);
  GXTexCoord2f32(ONE, Z);
  GXPosition3f32(X + WIDTH, Y + HEIGHT, z);
  GXTexCoord2f32(ONE, ONE);
  GXPosition3f32(X, Y + HEIGHT, z);
  GXTexCoord2f32(Z, ONE);
  GX_BATCH_END();
  CameraSetPass(-1);
}
#pragma pop

/* tu file GfxCopyAlpha */
#pragma push
#pragma force_active on
// takes the alpha of a part of the frame buffer as a picture
void GfxCopyAlpha(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, void *TARGET) {
    GXSetTexCopySrc((u16) X, (u16) Y, (u16) WIDTH, (u16) HEIGHT);
    GXSetTexCopyDst((u16)PORT_COPY_WIDTH(FEPOR_COPY_A8, TARGET, WIDTH, HEIGHT, 0x27), (u16)HEIGHT, GX_CTF_A8, 0);
    GXCopyTex(TARGET, 0);
    GXPixModeSync();
    (*(M2C_UNK (*)())&(*(M2C_UNK (*)())&GXInvalidateTexAll))();
}
#pragma pop

/* tu file GfxDarkenByAlpha */
#pragma push
#ifndef PORT_AURORA
#define WGPIPE (*(volatile f32 *)0xCC008000)
#endif
static inline void put_place(f32 X, f32 Y, f32 Z) {
#ifndef PORT_AURORA
  WGPIPE = X;
  WGPIPE = Y;
  WGPIPE = Z;
#else
  GXPosition3f32(X, Y, Z);
  // the console draws a vertex without a colour white, aurora draws it clear and the alpha test would drop the quad
  GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
#endif
}

#pragma force_active on
// darkens a rectangle by the alpha of the frame buffer
void GfxDarkenByAlpha(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT) {
    f32 Z = 0.0f;

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
#ifdef PORT_AURORA
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
#endif
    GXCacheNumTexGens(0);
    GXCacheNumChans(1U);
    GXCacheChanCtrl(4, 0U, 1, 1, 0U, 0, 2);
    GXCacheNumTevStages(1);
    GXCacheTevOrder(0, 0xFF, 0xFF, 4);
    GXCacheTevOp(0, 4U);
    GXCacheZMode(0U, 3, 0U);
    GXCacheBlendMode(1, 0, 7, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    put_place(X, Y, Z);
    put_place(X + WIDTH, Y, Z);
    put_place(X + WIDTH, Y + HEIGHT, Z);
    put_place(X, Y + HEIGHT, Z);
    GX_BATCH_END();
    CameraSetPass(-1);
}
#pragma pop

/* tu file GfxFillAlpha */
#pragma push
#ifndef PORT_AURORA
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#endif
#ifdef PORT_GAME_SDK
void GXSetAlphaUpdate(u8 a);
void GXSetColorUpdate(u8 a);
#endif
PORT_C_BEGIN
extern GXColor lbl_8037A918;
PORT_C_END

static inline void GXPosition3f32__64(const f32 x, const f32 y, const f32 z) {
  GXPosition3f32(x, y, z);
}

// the f64 round trip adds an instruction per coordinate that mwcc removes again. they move its 100-instruction block
// split ahead of the third colour, which keeps the original schedule of the quad
static inline void put_place_2(f64 X, f64 Y, f64 Z) {
  GXPosition3f32__64(X, Y, Z);
}

#pragma use_lmw_stmw on
#pragma force_active on
// fills the alpha of a part of the frame buffer. each byte of CORNERS is for one corner
void GfxFillAlpha(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, GXColor *CORNERS) {
  GXColor DEFAULT = lbl_8037A918;
  f32 Z = 0.0f;

  if (CORNERS == NULL) {
    CORNERS = &DEFAULT;
  }
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXCacheNumTexGens(0);
  GXCacheNumTevStages(1);
  GXCacheTevOp(0, 4);
  GXCacheTevOrder(0, 0xFF, 0xFF, 4);
  GXCacheBlendMode(0, 0, 0, 0);
  GXCacheZMode(0, 3, 0);
  GXCacheAlphaCompare(0, 0, 1, 7, 0);
  GXSetColorUpdate(0);
  GXSetAlphaUpdate(1);
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
  put_place_2((f32)X, (f32)Y, Z);
  GXColor4u8(0, 0, 0, CORNERS->r);
  put_place_2((f32)(X + WIDTH), (f32)Y, Z);
  GXColor4u8(0, 0, 0, CORNERS->g);
  put_place_2((f32)X, (f32)(Y + HEIGHT), Z);
  GXColor4u8(0, 0, 0, CORNERS->b);
  put_place_2((f32)(X + WIDTH), (f32)(Y + HEIGHT), Z);
  GXColor4u8(0, 0, 0, CORNERS->a);
  GX_BATCH_END();
  GXSetAlphaUpdate(0);
  GXSetColorUpdate(1);
  CameraSetPass(-1);
}
#pragma pop

/* tu file EaseUpAndDown */
#pragma push
#pragma force_active on
// a value that goes up and down in a straight line, once in PERIOD
f32 EaseUpAndDown(s32 PERIOD, s32 TIME, f32 LOW, f32 HIGH) {
    s32 PLACE;
    s32 HALF;

    HALF = PERIOD >> 1;
    PLACE = TIME % PERIOD;
    if (PLACE < HALF) {
        return LOW + (((f32) PLACE * (HIGH - LOW)) / (f32) HALF);
    }
    return HIGH + (((f32) (PLACE - HALF) * (LOW - HIGH)) / (f32) HALF);
}
#pragma pop

/* tu file EaseStraight */
#pragma push
#pragma force_active on
// a value on its way in a straight line
f32 EaseStraight(f32 FROM, f32 TO, f32 DURATION, f32 TIME) {
    return FROM + ((TIME * (TO - FROM)) / DURATION);
}
#pragma pop

/* tu file EaseIn */
#pragma push
#pragma force_active on
// one that starts slowly, more so for a higher POWER
f32 EaseIn(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME) {
  f32 WAY = TO - FROM;
  f32 TOP = TIME;
  f32 BOTTOM = DURATION;
  s32 i;
  for (i = 1; i < POWER; i++) {
    TOP *= TIME;
    BOTTOM *= DURATION;
  }
  return FROM + WAY * TOP / BOTTOM;
}
#pragma pop

/* tu file EaseOut */
#pragma push
#pragma force_active on
// one that ends slowly
f32 EaseOut(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME) {
  f32 LEFT = DURATION - TIME;
  f32 WAY = TO - FROM;
  f32 TOP = LEFT;
  f32 BOTTOM = DURATION;
  s32 i;
  for (i = 1; i < POWER; i++) {
    TOP *= LEFT;
    BOTTOM *= DURATION;
  }
  return FROM + (WAY - WAY * TOP / BOTTOM);
}
#pragma pop

/* tu file CameraScreenToWorld */
#pragma push
#include "game/gfx/camera_record.h"
PORT_C_BEGIN
void PSMTX44MultVec(f32 (*m)[4], Vec *src, Vec *dst);
PORT_C_END
#ifndef PORT_AURORA
void C_MTX44Inverse(void *src, Mtx44 inv);
#endif

static inline f32 straight_4(Vec *NEAR_POINT, Vec *FAR_POINT, f32 Z, f32 FROM, f32 TO) { return FROM + ((Z - NEAR_POINT->z) * (TO - FROM)) / (FAR_POINT->z - NEAR_POINT->z); }
#pragma force_active on
// the point in the world that a point of the screen shows at the height of PLACE
void CameraScreenToWorld(u8 *CAMERA, Vec *SCREEN, Vec *PLACE) {
    Mtx44 INVERSE;
    Vec NEAR_POINT;
    Vec FAR_POINT;

    if (CAMERA == 0) {
        CAMERA = (u8 *)CameraGet();
    }
#ifdef PORT_AURORA
    if (!C_MTX44Inverse(((Cam80375590 *)CAMERA)->VIEW_PROJECTION, INVERSE)) {
      return;
    }
#else
    C_MTX44Inverse(((Cam80375590 *)CAMERA)->VIEW_PROJECTION, INVERSE);
#endif
    NEAR_POINT = *SCREEN;
    FAR_POINT = NEAR_POINT;
    FAR_POINT.z += (100.0f);
    PSMTX44MultVec(INVERSE, &NEAR_POINT, &NEAR_POINT);
    PSMTX44MultVec(INVERSE, &FAR_POINT, &FAR_POINT);
    PLACE->x = straight_4(&NEAR_POINT, &FAR_POINT, PLACE->z, NEAR_POINT.x, FAR_POINT.x);
    PLACE->y = straight_4(&NEAR_POINT, &FAR_POINT, PLACE->z, NEAR_POINT.y, FAR_POINT.y);
    PLACE->z = SCREEN->z;
}
#pragma pop

/* tu file CameraWorldToScreen */
#pragma push
#ifdef PORT_GAME_SDK
void GXGetViewportv(f32 *);
void GXProject(f32, f32, f32, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
#endif

#pragma force_active on
#ifdef __MWERKS__
// where a point in the world is on the screen
void CameraWorldToScreen(void *CAMERA, const Vec *POSITION, Vec *PROJECTED) {
  f32 PM[7];
  f32 VP[6];

  if (CAMERA == NULL) {
    CAMERA = (*(void *(*)(void))&(*(void *(*)(void))&CameraGet))();
  }
  PM[0] = (0.0f);
  PM[1] = ((Cam80375590 *)CAMERA)->PROJECTION[0][0];
  PM[2] = ((Cam80375590 *)CAMERA)->PROJECTION[0][2];
  PM[3] = ((Cam80375590 *)CAMERA)->PROJECTION[1][1];
  PM[4] = ((Cam80375590 *)CAMERA)->PROJECTION[1][2];
  PM[5] = ((Cam80375590 *)CAMERA)->PROJECTION[2][2];
  PM[6] = ((Cam80375590 *)CAMERA)->PROJECTION[2][3];
  GXGetViewportv(VP);
  GXProject(POSITION->x, POSITION->y, POSITION->z, ((Cam80375590 *)CAMERA)->view, PM, VP, &PROJECTED->x, &PROJECTED->y,
    &PROJECTED->z);
}
#else
void CameraWorldToScreen(Cam80375590 *CAMERA, const Vec *POSITION, Vec *PROJECTED) {
  f32 VP[6];

  if (CAMERA == NULL) {
    CAMERA = CameraGet();
  }
  f32 PM[7] = {0.0f, CAMERA->PROJECTION[0][0], CAMERA->PROJECTION[0][2], CAMERA->PROJECTION[1][1],
               CAMERA->PROJECTION[1][2], CAMERA->PROJECTION[2][2], CAMERA->PROJECTION[2][3]};
  GXGetViewportv(VP);
  GXProject(POSITION->x, POSITION->y, POSITION->z, CAMERA->view, PM, VP,
            &PROJECTED->x, &PROJECTED->y, &PROJECTED->z);
  PROJECTED->x = PORT_TO_2D_X(PROJECTED->x);
}
#endif
#pragma pop

/* tu file GfxToolsStaticInit */
#pragma push
PORT_C_BEGIN
extern s32 lbl_80375570;
PORT_C_END

#pragma push
#pragma force_active on
PORT_C_ENTRY void GfxToolsStaticInit(void) {
    lbl_80375570 = 0;
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma force_active on
PORT_CTOR_ENTRY static void *const GfxToolsStaticInit__ctor = (void *)GfxToolsStaticInit;
#pragma pop

/* tu file ListBarFrameTop */
#pragma push
#pragma force_active on
s32 ListBarFrameTop(void) {
    return 0;
}
#pragma pop

/* tu file ListBarFrameMiddle */
#pragma push
#pragma force_active on
s32 ListBarFrameMiddle(void) {
    return 1;
}
#pragma pop

/* tu file ListBarFrameBottom */
#pragma push
#pragma force_active on
s32 ListBarFrameBottom(void) {
    return 2;
}
#pragma pop

/* tu file ListBarSliderTop */
#pragma push
#pragma force_active on
s32 ListBarSliderTop(void) {
    return 6;
}
#pragma pop

/* tu file ListBarSliderMiddle */
#pragma push
#pragma force_active on
s32 ListBarSliderMiddle(void) {
    return 7;
}
#pragma pop

/* tu file ListBarSliderBottom */
#pragma push
#pragma force_active on
s32 ListBarSliderBottom(void) {
    return 8;
}
#pragma pop
