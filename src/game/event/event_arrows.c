#include "m2c/m2c_prelude.h"
#include "m2c/port_runtime.h"
#include "game/map/game_state.h"
#include "game/event/event_arrows_work.h"
#include "game/system/proc_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/gx_batch.h"
#define GX_COLOR_BYTES_PLAIN
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/vec3.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/proc.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/gx_cache.h"
#include "game/proto/arena.h"
#include "game/proto/event_arrows.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the arrows that events draw over the map, a few points and a curve through them that grows with time (E_EventArrowManager). the
// script calls EventArrow* are in event_arrow_register_calls.c and the files behind it

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "E_EventArrowManager";
  P[29] = "etc/mizo.tpl";
}

#pragma cplusplus on
extern "C" {
void CameraAddDraw(s32 PRIORITY, void *CALLBACK, void *OBJECT);
Mtx *CameraGetView(void);
extern void *EventArrowPicture;
extern ProcWord EventArrowsScript[];
void EventArrowUpdate(EventArrow *ARROW);
void EventArrowDraw(EventArrow *ARROW);
void EventArrowConstruct(EventArrow *ARROW);
#ifdef __MWERKS__
void BMSetCursor(void *STATE, f32 X, f32 Y);
void *__construct_new_array(void *BLOCK, void (*CONSTRUCT)(EventArrow *), void (*DESTROY)(EventArrow *), u32 SIZE, u32 COUNT);
#endif
#ifdef PORT_GAME_SDK
void GXBegin(s32 PRIMITIVE, s32 FORMAT, u16 COUNT);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(Mtx MATRIX, u32 SLOT);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, u8 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
void PSVECNormalize(Vec *FROM, Vec *TO);
void PSMTXConcat(const Mtx A, const Mtx B, Mtx TO);
void PSMTXTrans(Mtx MATRIX, f32 X, f32 Y, f32 Z);
#endif
}

PORT_ALIGNED(4, PORT_SECTION(".sdata2") GXColor lbl_803791E8) = {0xFF, 0xFF, 0xFF, 0xFF};
// the colour of a new arrow
PORT_ALIGNED(4, PORT_SECTION(".sdata2") GXColor EventArrowDefaultColor) = {0x00, 0x40, 0x80, 0xFF};

// the runtime keeps the size of an array of objects in front of it
#define ARRAY_HEADER 16
#define FADE_OUT_MS 500.0f

static inline bool is_50_hz(void) {
  return (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60);
}

static inline s32 ticks_of(f32 MILLISECONDS) {
  f32 TICK = is_50_hz() ? 20.0f : 16.666666f;
  return MILLISECONDS / TICK;
}

#pragma use_lmw_stmw on
#pragma force_active on
extern "C" {
// removes all arrows
void EventArrowsEnd(void) {
  ProcEndScript(EventArrowsScript);
}
}

static inline s32 has_arrived(const EventArrow *ARROW) {
  return ARROW->TIME >= ARROW->TARGET;
}

static inline u8 all_have_arrived(EventArrowProc *PROC) {
  s32 i;
  for (i = 0; i < EVENT_ARROWS; i++) {
    if (has_arrived(&PROC->W.ARROWS[i]) == 0) {
      return 0;
    }
  }
  return 1;
}

extern "C" {
// whether an arrow still grows
u8 EventArrowsAreGrowing(void) {
  EventArrowProc *PROC = PROC_VIEW_OF(EventArrowProc, ProcFind(EventArrowsScript));
  if (PROC == NULL) {
    return 0;
  }
  if (all_have_arrived(PROC)) {
    return 0;
  }
  return 1;
}

// one of the arrows. the first call makes them all
EventArrow *EventArrowGet(sptr INDEX) {
  EventArrowProc *PROC = PROC_VIEW_OF(EventArrowProc, ProcFind(EventArrowsScript));
  if (PROC == NULL) {
    PROC = PROC_VIEW_OF(EventArrowProc, ProcStart(EventArrowsScript, (Proc802B0BB8 *)3));
  }
  return &PROC->W.ARROWS[INDEX];
}
}

static inline void finish(EventArrow *ARROW) {
  ARROW->TIME = ARROW->START = ARROW->TARGET;
}

extern "C" {
// runs on every tick. while the player skips an event all arrows are at their end at once
void EventArrowsUpdate(EventArrowProc *PROC) {
  s32 i;

  if (lbl_803753B0 & 1) {
    finish(&PROC->W.ARROWS[0]);
    finish(&PROC->W.ARROWS[1]);
    finish(&PROC->W.ARROWS[2]);
    finish(&PROC->W.ARROWS[3]);
    finish(&PROC->W.ARROWS[4]);
    finish(&PROC->W.ARROWS[5]);
    finish(&PROC->W.ARROWS[6]);
    finish(&PROC->W.ARROWS[7]);
  }
  for (i = 0; i < EVENT_ARROWS; i++) {
    EventArrowUpdate(&PROC->W.ARROWS[i]);
    CameraAddDraw(2, (void *)EventArrowDraw, &PROC->W.ARROWS[i]);
  }
}

void EventArrowsKill(void *PROCESS) {
  EventArrowProc *PROC = (EventArrowProc *)PROCESS;
  EventArrow *ARROWS = PROC->W.ARROWS;
  if (ARROWS != NULL) {
    // rule: bytes delete [] of the runtime, the size of the array is in front of it
    ArenaFreeTagged((u8 *)ARROWS - ARRAY_HEADER);
#ifndef __MWERKS__
    PROC->W.ARROWS = NULL;
#endif
  }
}

void EventArrowsInit(void *PROCESS) {
  EventArrowProc *PROC = (EventArrowProc *)PROCESS;
  void *BLOCK = ArenaAllocPlain(ARRAY_HEADER + sizeof(EventArrow) * EVENT_ARROWS);
#ifdef __MWERKS__
  PROC->W.ARROWS = (EventArrow *)__construct_new_array(BLOCK, EventArrowConstruct, 0, sizeof(EventArrow), EVENT_ARROWS);
#else
  PROC->W.ARROWS = (EventArrow *)port_rt_construct_new_array(BLOCK, [](void *ARROW) { EventArrowConstruct((EventArrow *)ARROW); }, NULL,
    sizeof(EventArrow), EVENT_ARROWS);
#endif
}

void EventArrowSetColor(GXColor *COLOR, GXColor FROM) {
  COLOR->r = FROM.r;
  COLOR->g = FROM.g;
  COLOR->b = FROM.b;
  COLOR->a = FROM.a;
}

void EventArrowSetFocus(EventArrow *ARROW, s8 MOVES_CURSOR) {
  ARROW->MOVES_CURSOR = MOVES_CURSOR;
}
}

// where on its way the tip is at a time, in points
static inline f32 tip_at(EventArrow *ARROW, f32 TIME) {
  s32 i;
  s32 COUNT;

  COUNT = ARROW->POINT_COUNT;
  if ((u32)COUNT < 2) {
    return 0.0f;
  }
  for (i = 0; i < COUNT; i++) {
    if ((f32)ARROW->TIMES[i] >= TIME) {
      break;
    }
  }
  if (i == 0) {
    return 0.0f;
  }
  if (ARROW->TIMES[i] == ARROW->TIMES[i - 1]) {
    return i - 1;
  }
  return EaseStraight(i - 1, i, ARROW->TIMES[i] - ARROW->TIMES[i - 1], TIME - ARROW->TIMES[i - 1]);
}

static inline Vec *point_before(EventArrow *ARROW, s32 INDEX) {
  if (INDEX == 0) {
    return &ARROW->POINTS[0];
  }
  return &ARROW->POINTS[INDEX - 1];
}

static inline Vec *point_after_next(EventArrow *ARROW, s32 INDEX) {
  if (INDEX == ARROW->POINT_COUNT - 2) {
    return &ARROW->POINTS[ARROW->POINT_COUNT - 1];
  }
  return &ARROW->POINTS[INDEX + 2];
}

static inline void set_color(GXColor *TO, GXColor COLOR) {
  TO->r = COLOR.r;
  TO->g = COLOR.g;
  TO->b = COLOR.b;
  TO->a = COLOR.a;
}

static inline void clear_arrow(EventArrow *ARROW) {
  ARROW->POINT_COUNT = 0;
  ARROW->CURVE_COUNT = 0;
  ARROW->TIP = 0.0f;
  ARROW->TIME = 0.0f;
  ARROW->START = 0.0f;
  ARROW->TARGET = 0.0f;
  ARROW->ELAPSED = 0.0f;
  ARROW->MOVES_CURSOR = 0;
  ARROW->FADE_TICKS = 0;
  set_color(&ARROW->COLOR, EventArrowDefaultColor);
}

// at right angles to the curve, from a point to the next one and from the one before it
static inline Vec across_to_next(const Vec *CURVE) {
  Vec ACROSS = {0.0f, 0.0f, 0.0f};
  ACROSS.x = -(CURVE[1].y - CURVE[0].y);
  ACROSS.y = CURVE[1].x - CURVE[0].x;
  return ACROSS;
}

static inline Vec across_from_last(const Vec *CURVE) {
  Vec ACROSS = {0.0f, 0.0f, 0.0f};
  ACROSS.x = CURVE[-1].y - CURVE[0].y;
  ACROSS.y = -(CURVE[-1].x - CURVE[0].x);
  return ACROSS;
}

static inline void mix(const Vec *FROM, Vec *TO, f32 PART) {
  TO->x = EaseStraight(FROM->x, TO->x, 1.0f, PART);
  TO->y = EaseStraight(FROM->y, TO->y, 1.0f, PART);
  TO->z = EaseStraight(FROM->z, TO->z, 1.0f, PART);
}

extern "C" {
// lets an arrow grow by a tick: where its tip is, the curve through all points, the directions across it, and then how much of the
// curve shows. the last step ends between two points of the curve
void EventArrowUpdate(EventArrow *ARROW) {
  Vec *CURVE;
  Vec *AFTER;
  Vec *BEFORE;
  s32 j;
  Vec *LAST_ACROSS;
  Vec *TIP_ACROSS;
  Vec *NEXT;
  Vec *OUT;
  s32 i;
  f32 PART;
  f32 LENGTH;
  s32 k;
  Vec *NORMAL;
  Vec ACROSS;
  Vec ACROSS_BEFORE;
  s32 WHOLE;
  Vec *LAST;
  Vec *TIP;

  ARROW->CURVE_COUNT = 0;
#ifndef __MWERKS__
  if (ARROW->POINT_COUNT > EVENT_ARROW_POINTS) return;
#endif
  if (ARROW->FADE_TICKS > 0) {
    ARROW->FADE_TICKS++;
    if (ARROW->FADE_TICKS == ticks_of(FADE_OUT_MS)) {
      ARROW->FADE_TICKS = 0;
      clear_arrow(ARROW);
    }
  }
  if (ARROW->POINT_COUNT >= 2 && !(ARROW->START >= ARROW->TARGET)) {
    ARROW->ELAPSED += 1.0f;
    if (ARROW->ELAPSED > ARROW->TARGET - ARROW->START) {
      ARROW->ELAPSED = ARROW->TARGET - ARROW->START;
    }
    ARROW->TIME = EaseOut(2, ARROW->START, ARROW->TARGET, ARROW->TARGET - ARROW->START, ARROW->ELAPSED);
    if (ARROW->TIME > ARROW->TARGET) {
      ARROW->TIME = ARROW->TARGET;
    }
    ARROW->TIP = tip_at(ARROW, ARROW->TIME);
    OUT = &ARROW->CURVE[1];
    i = 0;
    ARROW->CURVE[0].x = ARROW->POINTS[0].x;
    ARROW->CURVE[0].y = ARROW->POINTS[0].y;
    ARROW->CURVE[0].z = ARROW->POINTS[0].z;
    for (; i < ARROW->POINT_COUNT - 1; i++) {
      BEFORE = point_before(ARROW, i);
      NEXT = &ARROW->POINTS[i + 1];
      AFTER = point_after_next(ARROW, i);
      for (k = 1; k <= EVENT_ARROW_STEPS; k++) {
        PART = k / (f32)EVENT_ARROW_STEPS;
        OUT->x = SplineBetween(BEFORE->x, ARROW->POINTS[i].x, NEXT->x, AFTER->x, PART);
        OUT->y = SplineBetween(BEFORE->y, ARROW->POINTS[i].y, NEXT->y, AFTER->y, PART);
        OUT->z = SplineBetween(BEFORE->z, ARROW->POINTS[i].z, NEXT->z, AFTER->z, PART);
        OUT++;
      }
    }
    // one more behind the last point, for its direction
    OUT->x = OUT[-1].x + (OUT[-1].x - OUT[-2].x);
    OUT->y = OUT[-1].y + (OUT[-1].y - OUT[-2].y);
    OUT->z = OUT[-1].z + (OUT[-1].z - OUT[-2].z);
    ARROW->CURVE_COUNT = (ARROW->POINT_COUNT - 1) * EVENT_ARROW_STEPS + 1;
    CURVE = ARROW->CURVE;
    NORMAL = ARROW->NORMALS;
    for (j = 0; j < ARROW->CURVE_COUNT; j++) {
      ACROSS = across_to_next(CURVE);
      PSVECNormalize(&ACROSS, &ACROSS);
      if (j > 0) {
        ACROSS_BEFORE = across_from_last(CURVE);
        PSVECNormalize(&ACROSS_BEFORE, &ACROSS_BEFORE);
        ACROSS.x = (ACROSS.x + ACROSS_BEFORE.x) / 2.0f;
        ACROSS.y = (ACROSS.y + ACROSS_BEFORE.y) / 2.0f;
      }
      NORMAL->x = ACROSS.x;
      NORMAL->y = ACROSS.y;
      NORMAL->z = ACROSS.z;
      CURVE++;
      NORMAL++;
    }
    LENGTH = 1.0f + EaseStraight(0.0f, ARROW->CURVE_COUNT - 1, ARROW->POINT_COUNT - 1, ARROW->TIP);
    if (ARROW->CURVE_COUNT > LENGTH) {
      WHOLE = LENGTH;
      if (0.0f == LENGTH - WHOLE) {
        ARROW->CURVE_COUNT = WHOLE;
      } else {
        ARROW->CURVE_COUNT = WHOLE + 1;
        LENGTH -= WHOLE;
        LAST = &ARROW->CURVE[ARROW->CURVE_COUNT - 2];
        TIP = &ARROW->CURVE[ARROW->CURVE_COUNT - 1];
        mix(LAST, TIP, LENGTH);
        LAST_ACROSS = &ARROW->NORMALS[ARROW->CURVE_COUNT - 2];
        TIP_ACROSS = &ARROW->NORMALS[ARROW->CURVE_COUNT - 1];
        mix(LAST_ACROSS, TIP_ACROSS, LENGTH);
      }
    }
    if (ARROW->MOVES_CURSOR && !(ARROW->TIME >= ARROW->TARGET)) {
      TIP = &ARROW->CURVE[ARROW->CURVE_COUNT - 1];
      BMSetCursor(&lbl_8033A708, TIP->x, TIP->y);
    }
  }
}

void EventArrowFadeOut(EventArrow *ARROW) {
  ARROW->FADE_TICKS = 1;
}

// lets it grow to the point it has at TIME
void EventArrowGrowTo(EventArrow *ARROW, s32 TIME) {
  ARROW->START = ARROW->TIME;
  ARROW->TARGET = (f32)TIME;
  ARROW->ELAPSED = 0.0f;
}
}

static inline void read_vector(const Vec *FROM, Vec *TO) {
  TO->x = FROM->x;
  TO->z = FROM->z;
  TO->y = FROM->y;
}

static inline void copy_vector(Vec *TO, const Vec *FROM) {
  TO->x = FROM->x;
  TO->y = FROM->y;
  TO->z = FROM->z;
}

#pragma push
#pragma opt_dead_assignments off
// a bubble sort
static inline void sort_points(EventArrow *ARROW) {
  s32 i;
  s32 j;
  s32 TIME;
  Vec POINT;
  for (i = 0; i < ARROW->POINT_COUNT; i++) {
    for (j = 0; j < ARROW->POINT_COUNT - i - 1; j++) {
      if (ARROW->TIMES[j] > ARROW->TIMES[j + 1]) {
        TIME = ARROW->TIMES[j];
        ARROW->TIMES[j] = ARROW->TIMES[j + 1];
        ARROW->TIMES[j + 1] = TIME;
        POINT = ARROW->POINTS[j];
        copy_vector(&ARROW->POINTS[j], &ARROW->POINTS[j + 1]);
        copy_vector(&ARROW->POINTS[j + 1], &POINT);
      }
    }
  }
}

// adds a point the tip gets to at TIME
extern "C" void EventArrowAddPoint(EventArrow *ARROW, s32 TIME, Vec *__restrict POINT) {
  Vec COPY;
  read_vector(POINT, &COPY);
  copy_vector(&ARROW->POINTS[ARROW->POINT_COUNT], &COPY);
  ARROW->TIMES[ARROW->POINT_COUNT] = TIME;
  ARROW->POINT_COUNT++;
  sort_points(ARROW);
  ARROW->TARGET = ARROW->TIMES[ARROW->POINT_COUNT - 1];
}
#pragma pop

// in tiles
static inline f32 half_width(void) {
  return 0.3f;
}

// the alpha goes in by reference, so that it is made a byte in front of the loop
static inline void band(Vec *POINT, Vec *ACROSS, const u8 &ALPHA, u8 BLUE, u8 GREEN, u8 RED) {
  GXPosition3f32(POINT->x + ACROSS->x * half_width(), POINT->y + ACROSS->y * half_width(), POINT->z);
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXPosition3f32(POINT->x - ACROSS->x * half_width(), POINT->y - ACROSS->y * half_width(), POINT->z);
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
}

extern "C" {
// draws an arrow: a band that goes from its colour to white, and a white tip of three triangles
void EventArrowDraw(EventArrow *ARROW) {
  Mtx PLACE;
  GXColor WHITE;
  Vec *CURVE;
  Vec *NORMAL;
  s32 ALPHA;
  s32 i;
  f32 PART;
  GXColor COLOR;
  Vec *TIP;
  Vec *ACROSS;

#ifndef __MWERKS__
  if (ARROW->CURVE_COUNT < 2 || (u32)ARROW->CURVE_COUNT > sizeof(ARROW->NORMALS) / sizeof(ARROW->NORMALS[0])) return;
#endif
  if (!(ARROW->POINT_COUNT == 0 || 0.0f == ARROW->TIP || ARROW->CURVE_COUNT == 0)) {
    // nothing below uses this picture
    if (EventArrowPicture == NULL) {
      EventArrowPicture = TexturesLoad("etc/mizo.tpl");
    }
    GXCacheCullMode(GX_CULL_NONE);
    // a little above the ground
    PSMTXTrans(PLACE, 0.0f, 0.0f, -0.01f);
    PSMTXConcat(*CameraGetView(), PLACE, PLACE);
    GXLoadPosMtxImm(PLACE, GX_PNMTX0);
    GXCacheCurrentMtx(GX_PNMTX0);
    WHITE = lbl_803791E8;
    GXCacheMatColor(GX_COLOR0A0, WHITE);
    GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheNumChans(1);
    GXCacheNumTevStages(1);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXCacheNumTexGens(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    CURVE = ARROW->CURVE;
    ALPHA = ARROW->COLOR.a;
    NORMAL = ARROW->NORMALS;
    if (ARROW->FADE_TICKS > 0) {
      PART = EaseStraight(255.0f, 0.0f, ticks_of(FADE_OUT_MS), ARROW->FADE_TICKS);
      ALPHA = ALPHA * PART / 255.0f;
    }
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, ARROW->CURVE_COUNT * 2);
    for (i = 0; i < ARROW->CURVE_COUNT; i++) {
      COLOR.r = EaseStraight(ARROW->COLOR.r, 255.0f, ARROW->CURVE_COUNT - 1, i);
      COLOR.g = EaseStraight(ARROW->COLOR.g, 255.0f, ARROW->CURVE_COUNT - 1, i);
      COLOR.b = EaseStraight(ARROW->COLOR.b, 255.0f, ARROW->CURVE_COUNT - 1, i);
      band(CURVE, NORMAL, ALPHA, COLOR.b, COLOR.g, COLOR.r);
      CURVE++;
      NORMAL++;
    }
    GX_BATCH_END();
    TIP = &ARROW->CURVE[ARROW->CURVE_COUNT - 1];
    ACROSS = &ARROW->NORMALS[ARROW->CURVE_COUNT - 1];
#define TIP_CORNER(X, Y) \
  GXPosition3f32(X, Y, TIP->z); \
  GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA)
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 9);
    TIP_CORNER(TIP->x + ACROSS->x * half_width(), TIP->y + ACROSS->y * half_width());
    TIP_CORNER(TIP->x - ACROSS->x * half_width(), TIP->y - ACROSS->y * half_width());
    TIP_CORNER(TIP->x + 2.0f * (ACROSS->y * half_width()), TIP->y - 2.0f * (ACROSS->x * half_width()));
    TIP_CORNER(TIP->x - ACROSS->x * half_width(), TIP->y - ACROSS->y * half_width());
    TIP_CORNER(TIP->x - 2.0f * (ACROSS->x * half_width()), TIP->y - 2.0f * (ACROSS->y * half_width()));
    TIP_CORNER(TIP->x + 2.0f * (ACROSS->y * half_width()), TIP->y - 2.0f * (ACROSS->x * half_width()));
    TIP_CORNER(TIP->x + ACROSS->x * half_width(), TIP->y + ACROSS->y * half_width());
    TIP_CORNER(TIP->x + 2.0f * (ACROSS->y * half_width()), TIP->y - 2.0f * (ACROSS->x * half_width()));
    TIP_CORNER(TIP->x + 2.0f * (ACROSS->x * half_width()), TIP->y + 2.0f * (ACROSS->y * half_width()));
    GX_BATCH_END();
  }
}

// a new arrow
void EventArrowConstruct(EventArrow *ARROW) {
  clear_arrow(ARROW);
}

PORT_SECTION(".data") ProcWord EventArrowsScript[10] = {
  0x00002003, (ProcWord)"E_EventArrowManager",
  0x0000200F, (ProcWord)&EventArrowsInit,
  0x00002004, (ProcWord)&EventArrowsKill,
  0x0000201A, (ProcWord)&EventArrowsUpdate,
  0x00000000,
  0x00000000
};
}
