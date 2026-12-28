#include "m2c/m2c_prelude.h"
#include "game/gfx/snow_flakes_work.h"
#include "game/gfx/scene_snow_work.h"
#include "game/gfx/drifting_lights_work.h"
#include "game/gfx/clouds_work.h"
#include "game/gfx/sand_work.h"
#include "game/system/proc_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gxcolor.h"
#include "game/port_wide.h"
#include "game/system/proc_commands.h"
#include "game/proto/system_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"
#include "game/proto/weather_2d.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "E_S2D";
  P[1] = "E_C2D";
  P[2] = "E_Sand";
  P[3] = "zmap/common.tpl";
  P[4] = "gmap/gmap.tpl";
}

// the weather over a scene, drawn on the flat layer: sand, clouds, drifting lights and snow. RectOpen starts them for a picture that
// has one of them

#ifdef PORT_GAME_SDK
f64 atan(f64 VALUE);
f64 cos(f64 ANGLE);
f64 sin(f64 ANGLE);
#endif

// the original passes the addresses of the four colours, a host the colours themselves
#ifdef __MWERKS__
#define SET_CORNER_COLORS(A, B, C, D) (*(void (*)(GXColor *, GXColor *, GXColor *, GXColor *))&Gfx2DSetCornerColors)(&(A), &(B), &(C), &(D))
#else
#define SET_CORNER_COLORS(A, B, C, D) Gfx2DSetCornerColors(A, B, C, D)
#endif

void SandDraw(SandProc *PROC);
void SandClose(void);
void CloudsDraw(CloudProc *PROC);
void CloudsClose(void);
void DriftingLightsInit(OrbitTrailProc *PROC);
void DriftingLightsDraw(OrbitTrailProc *PROC);
void DriftingLightsClose(OrbitTrailProc *PROC);
void DriftingLightsLoad(void);
void SnowAddFlakes(SnowEmitterProc *PROC);
void SnowClose(void);
void SnowLoad(void);
void SnowFlakesRun(SnowParticlesProc *PROC);
void SnowFlakesDraw(SnowParticlesProc *PROC);

// the pictures of the weather that is there now
extern ResFixHdr *WEATHER_PICTURES;
// how the flakes fall: the step of the last one, the middle and the range of the steps to the side and down, and how solid the
// slowest and the fastest are
extern s32 SNOW_FALL_STEP;
extern s32 SNOW_DRIFT;
extern s32 SNOW_FALL;
extern s32 SNOW_DRIFT_RANGE;
extern s32 SNOW_FALL_RANGE;
extern u8 SNOW_ALPHA_SLOW;
extern u8 SNOW_ALPHA_FAST;

#pragma force_active on

// white for each corner of the sand
PORT_SECTION(".sdata2") GXColor lbl_80379EF0 = {255, 255, 255, 0};
PORT_SECTION(".sdata2") GXColor lbl_80379EF4 = {255, 255, 255, 0};
PORT_SECTION(".sdata2") GXColor lbl_80379EF8 = {255, 255, 255, 0};
PORT_SECTION(".sdata2") GXColor lbl_80379EFC = {255, 255, 255, 0};

PORT_SECTION(".data") ProcWord SNOW_FLAKES_SCRIPT[4] = {
  0x1027,
  0x201A, (ProcWord)&SnowFlakesRun,
  0
};

PORT_SECTION(".data") ProcWord SCENE_SNOW_SCRIPT[9] = {
  0x00002003, (ProcWord)"E_S2D",
  0x00002004, (ProcWord)&SnowClose,
  0x0000200F, (ProcWord)&SnowLoad,
  0x0000201A, (ProcWord)&SnowAddFlakes,
  0x00000000
};

PORT_SECTION(".data") ProcWord DRIFTING_LIGHTS_SCRIPT[7] = {
  0x00002004, (ProcWord)&DriftingLightsClose,
  0x0000200F, (ProcWord)&DriftingLightsLoad,
  0x0000201A, (ProcWord)&DriftingLightsDraw,
  0x00000000
};

PORT_SECTION(".data") ProcWord CLOUDS_SCRIPT[8] = {
  0x00002003, (ProcWord)"E_C2D",
  0x00001007,
  0x00002004, (ProcWord)&CloudsClose,
  0x0000201A, (ProcWord)&CloudsDraw,
  0x00000000
};

PORT_SECTION(".data") ProcWord SAND_SCRIPT[8] = {
  0x00002003, (ProcWord)"E_Sand",
  0x00001007,
  0x00002004, (ProcWord)&SandClose,
  0x0000201A, (ProcWord)&SandDraw,
  0x00000000
};

// the process moved by one item of its array, so the next item is the first one. the loops over two layers and three flakes go so
#define NEXT_ITEM(PROC, ITEMS) ((void *)((u8 *)(PROC) + sizeof((ITEMS)[0])))

// a light wind. DEPTH 0 and below is the usual one
void SandStartLight(uptr PARENT, f32 DEPTH) {
  SandProc *PROC;

  if (PARENT == 0) PARENT = PROC_PRIORITY_DEFAULT;
  PROC = (SandProc *)ProcStart(SAND_SCRIPT, (void *)PARENT);
  if (DEPTH <= 0.0f) DEPTH = 898.0f;
  PROC->W.DEPTH = DEPTH;
  PROC->W.LAYERS[0].STEP_X = -2;
  PROC->W.LAYERS[0].STEP_Y = 0;
  PROC->W.LAYERS[0].TOP_ALPHA = 0;
  PROC->W.LAYERS[0].BOTTOM_ALPHA = 0x45;
  PROC->W.LAYERS[1].STEP_X = -6;
  PROC->W.LAYERS[1].STEP_Y = 0;
  PROC->W.LAYERS[1].TOP_ALPHA = 0;
  PROC->W.LAYERS[1].BOTTOM_ALPHA = 0x55;
  TexturesLoadSlot(&WEATHER_PICTURES, "zmap/common.tpl");
}

// a sandstorm
void SandStart(void *PARENT, f32 DEPTH) {
  SandProc *PROC;

  if (PARENT == NULL) {
    PARENT = (void *)PROC_PRIORITY_DEFAULT;
  }
  PROC = (SandProc *)ProcStart(SAND_SCRIPT, PARENT);
  if (DEPTH <= 0.0f) {
    DEPTH = 898.0f;
  }
  PROC->W.DEPTH = DEPTH;
  PROC->W.LAYERS[0].STEP_X = -16;
  PROC->W.LAYERS[0].STEP_Y = 0;
  PROC->W.LAYERS[0].TOP_ALPHA = 0x10;
  PROC->W.LAYERS[0].BOTTOM_ALPHA = 0x20;
  PROC->W.LAYERS[1].STEP_X = -44;
  PROC->W.LAYERS[1].STEP_Y = 0;
  PROC->W.LAYERS[1].TOP_ALPHA = 0x20;
  PROC->W.LAYERS[1].BOTTOM_ALPHA = 0x40;
  TexturesLoadSlot(&WEATHER_PICTURES, "zmap/common.tpl");
}

#pragma push
#pragma opt_common_subs off
void SandDraw(SandProc *PROC) {
  s32 i;
  SandProc *AT;
  f32 DEPTH;
  GXColor COLOR3, BOTTOM_LEFT, COLOR2, BOTTOM_RIGHT, COLOR1, TOP_RIGHT, COLOR0, TOP_LEFT;

  AT = PROC;
  for (i = 0; i < 2; i++) {
    AT->W.LAYERS[0].X += AT->W.LAYERS[0].STEP_X;
    AT->W.LAYERS[0].Y += AT->W.LAYERS[0].STEP_Y;
    DEPTH = PROC->W.DEPTH - i;
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, DEPTH, 1.0f);
    Gfx2DStatePicture(WEATHER_PICTURES, 6, 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(3);
    Gfx2DSetRect(0.0f, 0.0f, 608.0f, 296.0f);
    Gfx2DSetPicturePart(AT->W.LAYERS[0].X / 8, AT->W.LAYERS[0].Y / 8, 304.0f, 148.0f);
    COLOR3 = lbl_80379EFC;
    COLOR3.a = AT->W.LAYERS[0].BOTTOM_ALPHA;
    BOTTOM_LEFT = COLOR3;
    COLOR2 = lbl_80379EF8;
    COLOR2.a = AT->W.LAYERS[0].BOTTOM_ALPHA;
    BOTTOM_RIGHT = COLOR2;
    COLOR1 = lbl_80379EF4;
    COLOR1.a = AT->W.LAYERS[0].TOP_ALPHA;
    TOP_RIGHT = COLOR1;
    COLOR0 = lbl_80379EF0;
    COLOR0.a = AT->W.LAYERS[0].TOP_ALPHA;
    TOP_LEFT = COLOR0;
    SET_CORNER_COLORS(TOP_LEFT, TOP_RIGHT, BOTTOM_RIGHT, BOTTOM_LEFT);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    AT = NEXT_ITEM(AT, AT->W.LAYERS);
  }
}
#pragma pop

void SandClose(void) {
  TexturesReleaseSlot(&WEATHER_PICTURES);
}

// a bright layer of clouds and a faster one that takes light away
void CloudsStart(uptr PARENT, f32 DEPTH) {
  CloudProc *PROC;

  if (PARENT == 0) {
    PARENT = PROC_PRIORITY_DEFAULT;
  }
  PROC = (CloudProc *)ProcStart(CLOUDS_SCRIPT, (Proc802B0BB8 *)PARENT);
  if (DEPTH <= 0.0f) {
    DEPTH = 949.0f;
  }
  PROC->W.DEPTH = DEPTH;
  PROC->W.LAYERS[0].STEP_X = -3;
  PROC->W.LAYERS[0].STEP_Y = -1;
  PROC->W.LAYERS[0].R = 0xFE;
  PROC->W.LAYERS[0].G = 0xFE;
  PROC->W.LAYERS[0].B = 0xFE;
  PROC->W.LAYERS[0].ALPHA = 0x5A;
  PROC->W.LAYERS[0].MODE = CLOUDS_ADD;
  PROC->W.LAYERS[0].Y = 0;
  PROC->W.LAYERS[0].X = 0;
  PROC->W.LAYERS[1].STEP_X = -6;
  PROC->W.LAYERS[1].STEP_Y = -2;
  PROC->W.LAYERS[1].R = 0x36;
  PROC->W.LAYERS[1].G = 0x3F;
  PROC->W.LAYERS[1].B = 0x55;
  PROC->W.LAYERS[1].ALPHA = 1;
  PROC->W.LAYERS[1].MODE = CLOUDS_SUBTRACT;
  PROC->W.LAYERS[1].Y = 0;
  PROC->W.LAYERS[1].X = 0;
  TexturesLoadSlot(&WEATHER_PICTURES, "gmap/gmap.tpl");
}

#pragma push
#pragma opt_common_subs off
void CloudsDraw(CloudProc *PROC) {
  s32 i;
  CloudProc *AT;
  f32 DEPTH;
  s32 BLEND;

  AT = PROC;
  for (i = 0; i < 2; i++) {
    DEPTH = PROC->W.DEPTH - i;
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, DEPTH, 1.0f);
    BLEND = 0;
    switch ((s16)AT->W.LAYERS[0].MODE) {
    case CLOUDS_COVER:
      BLEND = 0x10;
      break;
    case CLOUDS_ADD:
      BLEND = 0x20;
      break;
    case CLOUDS_SUBTRACT:
      BLEND = 0x30;
      break;
    }
    Gfx2DStatePicture(WEATHER_PICTURES, 10, BLEND | 1);
    PORT_WIDE_PICTURE(&Gfx2DQueue->st.a, "gmap/clouds");
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(0.0f, 0.0f, 608.0f, 448.0f);
    Gfx2DSetPicturePart(AT->W.LAYERS[0].X / 8.0f, AT->W.LAYERS[0].Y / 8.0f, 608.0f, 448.0f);
    Gfx2DSetColor(AT->W.LAYERS[0].R, AT->W.LAYERS[0].G, AT->W.LAYERS[0].B, AT->W.LAYERS[0].ALPHA);
    Gfx2DEndDraw();
    AT->W.LAYERS[0].X = (AT->W.LAYERS[0].X + AT->W.LAYERS[0].STEP_X) & 0xFFF;
    AT->W.LAYERS[0].Y = (AT->W.LAYERS[0].Y + AT->W.LAYERS[0].STEP_Y) & 0xFFF;
    AT = NEXT_ITEM(AT, AT->W.LAYERS);
  }
}
#pragma pop

void CloudsClose(void) {
  TexturesReleaseSlot(&WEATHER_PICTURES);
}

void DriftingLightsStart(void *PARENT) {
  OrbitTrailProc *PROC = (OrbitTrailProc *)ProcStart(DRIFTING_LIGHTS_SCRIPT, (Proc802B0BB8 *)PARENT);

  if (PROC != NULL) {
    DriftingLightsInit(PROC);
  }
}

// a full turn as 0x4000 and as 256, in radians
#define ANGLE_16384 0.000383495208f
#define ANGLE_256 0.0245436933f
#define RADIANS_TO_256 40.7436637878418f

static inline void move_light(DriftingLight *LIGHT) {
  f32 STEP_X;
  f32 STEP_Y;

  if (LIGHT->LIFE == 0) return;
  LIGHT->AGE++;
  LIGHT->LIFE--;
  STEP_X = LIGHT->SPEED * (f32)cos(ANGLE_256 * LIGHT->DIRECTION) / 64.0f;
  STEP_Y = LIGHT->SPEED * (f32)sin(ANGLE_256 * LIGHT->DIRECTION) / 64.0f;
  LIGHT->X += STEP_X;
  LIGHT->Y += STEP_Y;
  LIGHT->DIRECTION += (s8)(GetVisualRnd() % 9 - 4);
  if (LIGHT->X < PORT_2D_LEFT(-64.0f) || LIGHT->X > PORT_2D_RIGHT(608.0f)) LIGHT->LIFE = 0;
  if (LIGHT->Y < -64.0f || LIGHT->Y > 448.0f) LIGHT->LIFE = 0;
}

static inline DriftingLight *find_free(OrbitTrailProc *PROC) {
  s32 i;

  for (i = 0; i < LIGHTS; i++) {
    if (PROC->W.PARTICLES[i].LIFE == 0) return &PROC->W.PARTICLES[i];
  }
  return NULL;
}

// new lights at the point, which go where it is going
static inline void add_lights(OrbitTrailProc *PROC, f32 DIRECTION) {
  DriftingLight *LIGHT;
  s32 i;
  s16 LIFE;
  f32 X;
  f32 Y;
  u8 SPEED;

  for (i = 0; i < PROC->W.COUNT; i++) {
    LIGHT = find_free(PROC);
    if (LIGHT == NULL) break;
    LIFE = GetVisualRnd() % 200 + 400;
    SPEED = GetVisualRnd() % PROC->W.SPEED_RANGE + PROC->W.BASE_SPEED;
    X = PROC->W.X;
    Y = PROC->W.Y;
    LIGHT->X = X;
    LIGHT->Y = Y;
    LIGHT->DIRECTION = DIRECTION;
    LIGHT->SPEED = SPEED;
    LIGHT->FB = GetVisualRnd();
    LIGHT->LIFE = LIFE;
    LIGHT->AGE = 0;
  }
}

static inline void move_lights(OrbitTrailProc *PROC) {
  s32 i;

  for (i = 0; i < LIGHTS; i++) {
    if (PROC->W.PARTICLES[i].LIFE != 0) {
      move_light(&PROC->W.PARTICLES[i]);
    }
  }
}

static inline void draw_origin(OrbitTrailProc *PROC, f32 DIRECTION) {
  f32 ANGLE;
  f32 COSINE;
  f32 SINE;

  if (PROC->W.SHOW_ORIGIN) {
    ANGLE = ANGLE_256 * DIRECTION;
    COSINE = cos(ANGLE);
    SINE = sin(ANGLE);
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 300.0f, 1.0f);
    Gfx2DStateTexture(0, 0);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(PROC->W.X - 4.0f, PROC->W.Y - 4.0f, 8.0f, 8.0f);
    Gfx2DSetColor(0xFF, 0, 0, 0xFF);
    Gfx2DEndDraw();
    Gfx2DBeginDraw(4);
    Gfx2DSetRect(PROC->W.X, PROC->W.Y, 32.0f * COSINE, 32.0f * SINE);
    Gfx2DSetColor(0xFF, 0xFF, 0, 0xFF);
    Gfx2DEndDraw();
  }
}

#pragma push
#pragma use_lmw_stmw on
// starts with 500 ticks at once, so the lights are everywhere from the beginning
void DriftingLightsInit(OrbitTrailProc *PROC) {
  f32 DIRECTION;
  f32 STEP_X;
  f32 ANGLE;
  s32 i;
  s32 TICK;

  PROC->W.PARTICLES = ArenaAllocPlain(LIGHTS * sizeof(DriftingLight));
  for (i = 0; i < (u32)LIGHTS; i++) {
    PROC->W.PARTICLES[i].LIFE = 0;
  }
  PROC->W.STEP_X = 53;
  PROC->W.STEP_Y = 64;
  PROC->W.ANGLE_X = 0;
  PROC->W.ANGLE_Y = 0;
  PROC->W.SHOW_ORIGIN = 0;
  PROC->W.COUNT = 1;
  PROC->W.BASE_SPEED = 10;
  PROC->W.SPEED_RANGE = 53;
  PROC->W.F4E = -4;
  PROC->W.F4F = 9;
  for (TICK = 0; TICK < 500; TICK++) {
    PROC->W.PREV_X = PROC->W.X;
    PROC->W.PREV_Y = PROC->W.Y;
    PROC->W.X = 296.0f * (f32)cos(ANGLE_16384 * PROC->W.ANGLE_X) + 304.0f;
    PROC->W.Y = 216.0f * (f32)sin(ANGLE_16384 * PROC->W.ANGLE_Y) + 224.0f;
    PROC->W.ANGLE_X += PROC->W.STEP_X;
    PROC->W.ANGLE_Y += PROC->W.STEP_Y;
    if (PROC->W.ANGLE_X >= 0x4000) PROC->W.ANGLE_X -= 0x4000;
    if (PROC->W.ANGLE_Y >= 0x4000) PROC->W.ANGLE_Y -= 0x4000;
    STEP_X = PROC->W.X - PROC->W.PREV_X;
    ANGLE = atan((PROC->W.Y - PROC->W.PREV_Y) / STEP_X);
    DIRECTION = ANGLE;
    DIRECTION *= RADIANS_TO_256;
    if (STEP_X < 0.0f) DIRECTION += 128.0f;
    add_lights(PROC, DIRECTION);
    draw_origin(PROC, DIRECTION);
    move_lights(PROC);
  }
}

// a light fades in after a second, and gets smaller in its last ticks
static inline void draw_light(DriftingLight *LIGHT) {
  s32 SIZE;
  s16 ALPHA;
  f32 HALF;

  if (LIGHT->LIFE == 0) return;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 898.0f, 1.0f);
  Gfx2DStatePicture(WEATHER_PICTURES, 10, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  SIZE = LIGHT->SPEED < LIGHT->LIFE ? LIGHT->SPEED : LIGHT->LIFE;
  HALF = SIZE;
  HALF /= 8.0f;
  HALF += 2.0f;
  Gfx2DSetCorners(LIGHT->X - HALF, LIGHT->Y - HALF, LIGHT->X + HALF, LIGHT->Y + HALF);
  Gfx2DSetPicturePart(0.0f, 0.0f, 1.0f, 1.0f);
  ALPHA = LIGHT->AGE - 60;
  if (ALPHA > 0xFF) ALPHA = 0xFF;
  if (ALPHA < 0) ALPHA = 0;
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DEndDraw();
}

static inline void move_and_draw_lights(OrbitTrailProc *PROC) {
  s32 i;

  for (i = 0; i < LIGHTS; i++) {
    if (PROC->W.PARTICLES[i].LIFE != 0) {
      move_light(&PROC->W.PARTICLES[i]);
      draw_light(&PROC->W.PARTICLES[i]);
    }
  }
}

void DriftingLightsDraw(OrbitTrailProc *PROC) {
  f32 DIRECTION;
  f32 STEP_X;
  f32 ANGLE;

  PROC->W.PREV_X = PROC->W.X;
  PROC->W.PREV_Y = PROC->W.Y;
  PROC->W.X = 296.0f * (f32)cos(ANGLE_16384 * PROC->W.ANGLE_X) + 304.0f;
  PROC->W.Y = 216.0f * (f32)sin(ANGLE_16384 * PROC->W.ANGLE_Y) + 224.0f;
  PROC->W.ANGLE_X += PROC->W.STEP_X;
  PROC->W.ANGLE_Y += PROC->W.STEP_Y;
  if (PROC->W.ANGLE_X >= 0x4000) PROC->W.ANGLE_X -= 0x4000;
  if (PROC->W.ANGLE_Y >= 0x4000) PROC->W.ANGLE_Y -= 0x4000;
  STEP_X = PROC->W.X - PROC->W.PREV_X;
  ANGLE = atan((PROC->W.Y - PROC->W.PREV_Y) / STEP_X);
  DIRECTION = ANGLE;
  DIRECTION *= RADIANS_TO_256;
  if (STEP_X < 0.0f) DIRECTION += 128.0f;
  add_lights(PROC, DIRECTION);
  draw_origin(PROC, DIRECTION);
  move_and_draw_lights(PROC);
}
#pragma pop

void DriftingLightsClose(OrbitTrailProc *PROC) {
  TexturesReleaseSlot(&WEATHER_PICTURES);
  ArenaFreeTagged(PROC->W.PARTICLES);
}

void DriftingLightsLoad(void) {
  TexturesLoadSlot(&WEATHER_PICTURES, "zmap/common.tpl");
}

// where VALUE stands between LOW and HIGH, as a number between FROM and TO
static inline s32 between(s32 VALUE, s32 LOW, s32 HIGH, u8 FROM, u8 TO) {
  return FROM + (VALUE - LOW) * (TO - FROM) / (HIGH - LOW);
}

// a fast flake is near: large and solid
static inline void set_look(SnowParticle *FLAKE, s32 MIDDLE, s32 RANGE) {
  s32 LOW = MIDDLE - RANGE;
  s32 HIGH = MIDDLE + RANGE;

  FLAKE->SIZE = between(FLAKE->STEP_Y, LOW, HIGH, 0, 7);
  FLAKE->SIZE += 2;
  FLAKE->COLOR = between(FLAKE->STEP_Y, LOW, HIGH, SNOW_ALPHA_SLOW, SNOW_ALPHA_FAST);
}

#pragma push
#pragma use_lmw_stmw on
// lets it snow, with flakes all over the screen from the beginning. three of them fall equally fast, and there are as many as there
// are free processes
void SnowStart(void *PARENT) {
  int i;
  SnowParticlesProc *AT;
  SnowEmitterProc *PROC;
  s32 RANGE;

  PROC = (SnowEmitterProc *)ProcStart(SCENE_SNOW_SCRIPT, PARENT);
  if (PROC != NULL) {
    SNOW_DRIFT = 0x8000;
    SNOW_DRIFT_RANGE = 0x4000;
    SNOW_FALL = 0x14000;
    SNOW_FALL_RANGE = 0xC000;
    SNOW_ALPHA_SLOW = 0x40;
    SNOW_ALPHA_FAST = 0xC0;
    PROC->W.RATE = 2.0f;
    PROC->W.COUNTDOWN = 0.0f;
    for (;;) {
      if (PROC_COUNT - ProcCount() < 1) break;
      AT = (SnowParticlesProc *)ProcStart(SNOW_FLAKES_SCRIPT, PROC_OF(PROC));
      for (i = 0; i < FLAKES_IN_PROCESS; i++) {
        AT->W.PARTICLES[0].X = GetVisualRnd() % (607 << 16);
        AT->W.PARTICLES[0].Y = GetVisualRnd() % (500 << 16);
        AT->W.PARTICLES[0].Y -= 200 << 16;
        AT->W.PARTICLES[0].LIFE = GetVisualRnd() % 300 + 300;
        if (i == 0) {
          RANGE = SNOW_FALL_RANGE;
          SNOW_FALL_STEP = SNOW_FALL - RANGE + GetVisualRnd() % (RANGE * 2);
          if (SNOW_FALL_STEP <= 0) {
            SNOW_FALL_STEP = -SNOW_FALL_STEP;
            if (SNOW_FALL_STEP == 0) {
              SNOW_FALL_STEP = 0x4000;
            }
          }
        }
        RANGE = SNOW_DRIFT_RANGE;
        AT->W.PARTICLES[0].STEP_X = SNOW_DRIFT - RANGE + GetVisualRnd() % (RANGE * 2);
        AT->W.PARTICLES[0].STEP_Y = SNOW_FALL_STEP;
        set_look(&AT->W.PARTICLES[0], SNOW_FALL, SNOW_FALL_RANGE);
        AT = NEXT_ITEM(AT, AT->W.PARTICLES);
      }
    }
  }
}

// new flakes above the screen
void SnowAddFlakes(SnowEmitterProc *PROC) {
  s32 i;
  SnowParticlesProc *AT;

  for (;;) {
    if (PROC->W.COUNTDOWN < 0.0f) {
      PROC->W.COUNTDOWN += PROC->W.RATE;
      return;
    }
    if (PROC_COUNT - ProcCount() < 1) {
      return;
    }
    AT = (SnowParticlesProc *)ProcStart(SNOW_FLAKES_SCRIPT, PROC_OF(PROC));
    for (i = 0; i < FLAKES_IN_PROCESS; i++) {
      AT->W.PARTICLES[0].X = PORT_2D_LEFT_FIX(GetVisualRnd() % PORT_SCREEN_W_FIX(608 << 16));
      AT->W.PARTICLES[0].Y = -(GetVisualRnd() & 0x3FFFFF);
      AT->W.PARTICLES[0].LIFE = GetVisualRnd() % 300 + 300;
      if (i == 0) {
        SNOW_FALL_STEP = (SNOW_FALL - SNOW_FALL_RANGE) + GetVisualRnd() % (SNOW_FALL_RANGE * 2);
        if (SNOW_FALL_STEP <= 0) {
          SNOW_FALL_STEP = -SNOW_FALL_STEP;
          if (SNOW_FALL_STEP == 0) {
            SNOW_FALL_STEP = 0x4000;
          }
        }
      }
      AT->W.PARTICLES[0].STEP_X = (SNOW_DRIFT - SNOW_DRIFT_RANGE) + GetVisualRnd() % (SNOW_DRIFT_RANGE * 2);
      AT->W.PARTICLES[0].STEP_Y = SNOW_FALL_STEP;
      set_look(&AT->W.PARTICLES[0], SNOW_FALL, SNOW_FALL_RANGE);
      AT = NEXT_ITEM(AT, AT->W.PARTICLES);
    }
    PROC->W.COUNTDOWN -= 1.0f;
  }
}
#pragma pop

void SnowClose(void) {
  TexturesReleaseSlot(&WEATHER_PICTURES);
}

void SnowLoad(void) {
  TexturesLoadSlot(&WEATHER_PICTURES, "zmap/common.tpl");
}

void SnowFlakesRun(SnowParticlesProc *PROC) {
  SnowFlakesDraw(PROC);
}

// draws a flake and moves it. at the side it comes in again on the other one, below the screen it is gone
static inline void draw_flake(SnowParticle *FLAKE, s32 *COUNT) {
  s32 DEPTH;

  if (FLAKE->LIFE >= 0) {
    DEPTH = 80;
    (*COUNT)++;
    if ((s8)FLAKE->SIZE < 8) DEPTH = 110;
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, DEPTH, 1.0f);
    Gfx2DStatePicture(WEATHER_PICTURES, 7, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect((s32)FLAKE->X >> 16, FLAKE->Y >> 16, (s8)FLAKE->SIZE, (s8)FLAKE->SIZE);
    Gfx2DSetDrawAlpha(FLAKE->COLOR);
    Gfx2DEndDraw();
    FLAKE->X += FLAKE->STEP_X;
    FLAKE->Y += FLAKE->STEP_Y;
    if ((s32)FLAKE->X < PORT_2D_LEFT_FIX(-0x80000)) FLAKE->X = PORT_2D_RIGHT_FIX(608 << 16);
    if ((s32)FLAKE->X > PORT_2D_RIGHT_FIX(609 << 16)) FLAKE->X = PORT_2D_LEFT_FIX(-0x70000);
    if (FLAKE->Y > 290 << 16) FLAKE->LIFE = -1;
  }
}

// ends when none of its flakes is left
void SnowFlakesDraw(SnowParticlesProc *PROC) {
  s32 COUNT = 0;

  draw_flake(&PROC->W.PARTICLES[0], &COUNT);
  draw_flake(&PROC->W.PARTICLES[1], &COUNT);
  draw_flake(&PROC->W.PARTICLES[2], &COUNT);
  if (COUNT == 0) {
    ProcEnd(PROC_OF(PROC));
  }
}
#pragma force_active off
