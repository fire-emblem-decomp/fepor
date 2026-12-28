#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif

#include "game/gfx/light_fog.h"
#include "game/proto/actor_widget.h"
#include "game/battle/lens_flare_record.h"
#include "game/widget/res_iface.h"
#include "game/widget/tex_db_record.h"
#include "game/proto/layout.h"
#include "game/mtx.h"
#endif
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/tex_db.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80281268(const char **P) {
  P[0] = "sky0";
  P[1] = "sun";
  P[2] = "lensflare";
  P[3] = "Rect";
  P[4] = "lensFade";
  P[5] = "flareNum";
  P[6] = "lens%d";
  P[7] = "LensFlare";
  P[8] = "lens";
  P[9] = "";
  P[10] = "%s %f, %f, %f";
  P[11] = "string constructor: n > max_size\012";
  P[12] = "Memory allocation failure";
}

/* tu file LensFlareUpdate */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#include "game/str.h"

#include "game/vec3.h"

struct Pt {
  s32 x, y;
};

struct Col {
  u8 pad[4];
  u8 r, g, b;
};

#ifdef __MWERKS__
// the widget of a picture, as far as its table is used here
struct Part {
  u8 PAD[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void set_position(f32 X, f32 Y, f32 Z);
  virtual void set_point(Pt POINT);
  virtual void set_xy(s32 X, s32 Y);
  virtual void v10();
  virtual void set_color(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
};

struct Mgr {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual Part *find(const char *KIND, const char *NAME);
};

struct Lens : Part {
  u8 pad44[0xAC - 0x44];
  Part *PARTS[16];
  f32 SCALE[16];
  Vec PREVIOUS;
  Vec DRIFT;
  Vec OFFSET;
};
#else
typedef LensFlare80167D9C Lens;
PORT_C_ENTRY Mtx44 *CameraGetViewProjection(void);
PORT_C_ENTRY void ActorGetJointPosition(GNode *, s32, Vec *);
#ifdef PORT_GAME_SDK
PORT_C_ENTRY void PSMTX44MultVec(const Mtx44, const Vec *, Vec *);
#endif
#endif

extern "C" {
#ifdef __MWERKS__
void *LayoutFindActor(Mgr *, const Str &);
s32 ActorWidgetFindJoint(void *, const char *);
void LayoutHideLayer(Mgr *, const Str &);
Vec ActorWidgetGetJointPlace(void *, const char *);
Vec SceneWidgetGetViewPosition(Lens *);
Vec SceneWidgetGetScreenPosition(Lens *);
#endif
}
#ifdef __MWERKS__
extern "C" {
void LayoutFadeLayer(Mgr *, const Str &, s32, f32);
}
#else
#include "game/widget/layer_functions.h"
#endif
extern "C" {
#ifdef __MWERKS__
Vec SceneWidgetGetPosition(sptr);
void *LayoutGetCamera(void *arg0);
Col *LightGet(s32);
#else
void *LightGet(s32 INDEX);
#endif
void GXPeekZ(u16, u16, u32 *);
#ifdef PORT_GAME_SDK
void PSVECAdd(const Vec *, const Vec *, Vec *);
f32 PSVECDistance(const Vec *, const Vec *);
f32 PSVECMag(const Vec *);
void PSVECNormalize(const Vec *, Vec *);
void PSVECScale(const Vec *, Vec *, f32);
void PSVECSubtract(const Vec *, const Vec *, Vec *);
#endif
extern const f32 lbl_80378C88;
#define K_0 lbl_80378C88
extern const f32 lbl_80378C8C;
#define K_320 lbl_80378C8C
extern const f32 lbl_80378C90;
#define K_240 lbl_80378C90
extern const f32 lbl_80378C94;
#define K_640 lbl_80378C94
extern const f32 lbl_80378C98;
#define K_480 lbl_80378C98
extern const f32 lbl_80378C9C;
#define K_MINUS_0_08 lbl_80378C9C
extern const f32 lbl_80378CA0;
#define K_0_08 lbl_80378CA0
extern const f32 lbl_80378CA4;
#define K_0_99 lbl_80378CA4
extern const f32 lbl_80378CA8;
#define K_0_001 lbl_80378CA8
extern const f32 lbl_80378CAC;
#define K_200 lbl_80378CAC
extern const f32 lbl_80378CB0;
#define K_300 lbl_80378CB0
extern const f32 lbl_80378CB4;
#define K_1 lbl_80378CB4
extern const f32 lbl_80378CB8;
#define K_255 lbl_80378CB8
extern const f32 lbl_80378CBC;
#define K_2 lbl_80378CBC

#ifdef __MWERKS__
#define HIDE_FLARE(LAYOUT) LayoutHideLayer(LAYOUT, Str("lensflare"))
#define FADE_FLARE(LAYOUT, STEP) LayoutFadeLayer(LAYOUT, Str("lensflare"), 1, STEP)
#define PICTURE_SET_XY(PICTURE, LEFT, TOP) (PICTURE)->set_xy(LEFT, TOP)
#define PICTURE_SET_POINT(PICTURE, POINT) (PICTURE)->set_point(POINT)
#define PICTURE_SET_COLOR(PICTURE, RED, GREEN, BLUE, ALPHA) (PICTURE)->set_color(RED, GREEN, BLUE, ALPHA)
#else
static inline void HIDE_FLARE(Layout800E8D50 *LAYOUT) {
  if (Widget800DFFEC *LAYER = LAYOUT->v2("Layer", "lensflare")) LAYER->SHOW = 0;
}
static inline void FADE_FLARE(Layout800E8D50 *LAYOUT, f32 STEP) {
  StrRaw NAME;
  port_str_init(&NAME, "lensflare");
  LayoutFadeLayer(LAYOUT, &NAME, 1, STEP);
  port_str_destroy(&NAME, -1);
}
static inline void PICTURE_SET_XY(Widget800E3540 *PICTURE, s32 LEFT, s32 TOP) {
  PICTURE->X = LEFT;
  PICTURE->Y = TOP;
}
static inline void PICTURE_SET_POINT(Widget800E3540 *PICTURE, const Pt &POINT) {
  PICTURE->X = POINT.x;
  PICTURE->Y = POINT.y;
}
static inline void PICTURE_SET_COLOR(Widget800E3540 *PICTURE, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  PICTURE->R = RED;
  PICTURE->G = GREEN;
  PICTURE->B = BLUE;
  PICTURE->A = ALPHA;
}
#endif

#pragma push
#pragma force_active on
// the lens flare over the sky of a battle, each tick. it follows the joint "sun" of the sky model, and sixteen pictures lie on
// the
// line from the sun through the middle of the screen, each at its own part of the way. without a sun it is hidden
#ifdef __MWERKS__
void LensFlareUpdate(Lens *FLARE) {
#else
PORT_C_ENTRY void LensFlareUpdate(LensFlare80167D9C *FLARE) {
#endif
  Vec CENTER;
  Vec SUN;
  Vec DIRECTION;
  Vec POINT;
  s32 FADE_ALPHA;
  s32 i;
  s32 ALPHA;
#ifdef __MWERKS__
  void *SKY;
#else
  Actor800E68A4 *SKY;
#endif
  f32 Y;
  f32 X;
  f32 REACH;
  f32 DISTANCE;
  u32 SEEN_DEPTH;
  Col *LIGHT_COLOR;
#ifdef __MWERKS__
  Mgr *LAYOUT;
#else
  Layout800E8D50 *LAYOUT;
#endif
  u8 RED;
  u8 GREEN;
  u8 BLUE;
  Vec STEP;
  Pt PIXEL;
  f32 FADE_DISTANCE;

#ifdef __MWERKS__
  LAYOUT = *(Mgr **)FLARE;
#else
  LAYOUT = static_cast<Layout800E8D50 *>(FLARE->RES);
#endif
  PIXEL.y = 0;
  PIXEL.x = 0;
  CENTER.z = K_0;
  CENTER.y = K_0;
  CENTER.x = K_0;
#ifdef __MWERKS__
  SKY = LayoutFindActor(LAYOUT, Str("sky0"));
#else
  SKY = static_cast<Actor800E68A4 *>(LAYOUT->v2("Actor", "sky0"));
#endif
  if (SKY != NULL) {
    if (ActorWidgetFindJoint(SKY, "sun") == -1) {
      HIDE_FLARE(LAYOUT);
      return;
    }
    {
#ifdef __MWERKS__
      const Vec &JOINT = ActorWidgetGetJointPlace(SKY, "sun");
      FLARE->set_position(JOINT.x, JOINT.y, JOINT.z);
#else
      Vec POSITION = {0.0f, 0.0f, 0.0f};
      ActorGetJointPosition(SKY->NODE, ActorWidgetFindJoint(SKY, "sun"), &POSITION);
      if (!(POSITION.x > -1000.0f && POSITION.x < 1000.0f)) {
        POSITION = {0.0f, 0.0f, 0.0f};
      }
      FLARE->POSITION = {POSITION.x, POSITION.y, POSITION.z};
#endif
    }
  } else {
    HIDE_FLARE(LAYOUT);
    return;
  }
  {
#ifdef __MWERKS__
    const Vec &AT = SceneWidgetGetViewPosition(FLARE);
    const Vec &PROJECTED = SceneWidgetGetScreenPosition(FLARE);
#else
    Vec PROJECTED = {FLARE->POSITION.x, FLARE->POSITION.y, FLARE->POSITION.z};
#ifdef PORT_AURORA
    C_MTX44MultVec(*CameraGetViewProjection(), &PROJECTED, &PROJECTED);
#else
    PSMTX44MultVec(*CameraGetViewProjection(), &PROJECTED, &PROJECTED);
#endif
#endif
    SUN.x = PROJECTED.x;
    SUN.y = PROJECTED.y;
    SUN.z = K_0;
    X = K_320 * PROJECTED.x + K_320;
    Y = K_240 * -PROJECTED.y + K_240;
  }
  // the depth drawn at the sun says whether something is in front of it
  if (X >= K_0 && X < K_640 && Y >= K_0 && Y < K_480) {
    GXPeekZ(X, Y, &SEEN_DEPTH);
  } else {
    SEEN_DEPTH = 0;
  }
  if (SEEN_DEPTH <= 0xFFC000) {
    FADE_FLARE(LAYOUT, K_MINUS_0_08);
  } else {
    FADE_FLARE(LAYOUT, K_0_08);
  }
  // while the camera turns the flare sits on the sun. when it stands still the flare drifts on a little the same way
  STEP.x = SUN.x - FLARE->PREVIOUS.x;
  STEP.y = SUN.y - FLARE->PREVIOUS.y;
#ifndef __MWERKS__
  STEP.z = K_0;
#endif
  if (K_0 == PSVECMag(&STEP)) {
    FLARE->OFFSET.x += FLARE->DRIFT.x;
    FLARE->OFFSET.y += FLARE->DRIFT.y;
    FLARE->DRIFT.x *= K_0_99;
    FLARE->DRIFT.y *= K_0_99;
  } else {
    PSVECNormalize(&STEP, &STEP);
    FLARE->DRIFT.x = K_0_001 * STEP.x;
    FLARE->DRIFT.y = K_0_001 * STEP.y;
    FLARE->OFFSET.y = K_0;
    FLARE->OFFSET.x = K_0;
  }
  FLARE->PREVIOUS.x = SUN.x;
  FLARE->PREVIOUS.y = SUN.y;
  SUN.x += FLARE->OFFSET.x;
  SUN.y += FLARE->OFFSET.y;
  {
#ifdef __MWERKS__
    sptr CAMERA_WIDGET = (sptr)LayoutGetCamera((void *)LAYOUT);
    const Vec &CAMERA_AT = SceneWidgetGetPosition(CAMERA_WIDGET);
    REACH = K_200 + CAMERA_AT.z;
#else
    const SceneWidget800DC430 *CAMERA = static_cast<const SceneWidget800DC430 *>(LayoutGetCamera(LAYOUT));
    REACH = K_200 + CAMERA->POSITION.z;
#endif
    REACH /= K_300;
  }
  DISTANCE = PSVECDistance(&CENTER, &SUN);
  PSVECSubtract(&CENTER, &SUN, &DIRECTION);
  if (K_0 != PSVECMag(&DIRECTION)) {
    PSVECNormalize(&DIRECTION, &DIRECTION);
#ifdef __MWERKS__
    LIGHT_COLOR = LightGet(0);
    RED = LIGHT_COLOR->r;
    GREEN = LIGHT_COLOR->g;
    BLUE = LIGHT_COLOR->b;
#else
    const Light80067370 *LIGHT = static_cast<const Light80067370 *>(LightGet(0));
    RED = LIGHT->DIFFUSE.r;
    GREEN = LIGHT->DIFFUSE.g;
    BLUE = LIGHT->DIFFUSE.b;
#endif
    // the nearer the sun is to the middle the brighter all of it is, and the screen with it
    if (DISTANCE > K_1) {
      ALPHA = 0;
    } else if (DISTANCE <= K_0) {
      ALPHA = 0xFF;
    } else {
      ALPHA = K_255 * (K_1 - DISTANCE * DISTANCE);
    }
    for (i = 0; i < 16; i++) {
      f32 SCALE = FLARE->SCALE[i];
      if (K_0 == SCALE) {
        if (FLARE->PARTS[i] != NULL) {
          PICTURE_SET_XY(FLARE->PARTS[i], X, Y);
          PICTURE_SET_COLOR(FLARE->PARTS[i], RED, GREEN, BLUE, ALPHA);
        }
      } else {
        PSVECScale(&DIRECTION, &POINT, REACH * (SCALE * DISTANCE));
        PSVECAdd(&SUN, &POINT, &POINT);
        POINT.x = K_320 * POINT.x + K_320;
        POINT.y = K_240 * -POINT.y + K_240;
        PIXEL.x = POINT.x;
        PIXEL.y = POINT.y;
        if (FLARE->PARTS[i] != NULL) {
          PICTURE_SET_POINT(FLARE->PARTS[i], PIXEL);
          PICTURE_SET_COLOR(FLARE->PARTS[i], RED, GREEN, BLUE, ALPHA);
        }
      }
    }
    FADE_DISTANCE = DISTANCE * K_2;
    if (FADE_DISTANCE > K_1) {
      FADE_ALPHA = 0;
    } else if (FADE_DISTANCE <= K_0) {
      FADE_ALPHA = 0xFF;
    } else {
      FADE_ALPHA = K_255 * (K_1 - FADE_DISTANCE);
    }
#ifdef __MWERKS__
    LAYOUT->find("Rect", "lensFade")->set_color(RED, GREEN, BLUE, FADE_ALPHA);
#else
    struct ResIface *RES = FLARE->RES;
    Widget800E3540 *FADE = (Widget800E3540 *)RES->v2("Rect", "lensFade");
    if (FADE != NULL) PICTURE_SET_COLOR(FADE, RED, GREEN, BLUE, FADE_ALPHA);
#endif
  }
}
#pragma pop
}
#pragma pop

/* tu file LensFlareDestroy */
#pragma push
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_8029DDF0[];
#endif
PORT_C_END

#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
#ifdef __MWERKS__
#include "game/battle/lens_flare_record.h"
// destroys a lens flare
PORT_C_ENTRY void *LensFlareDestroy(u8 *OBJECT, s16 DELETES) {
  LensFlare80167D9C *LENS = (LensFlare80167D9C *)OBJECT;
  if (OBJECT) {
    LENS->SCENE.WIDGET.VT = STATIC_VTABLE(lbl_8029DDF0);
    if (OBJECT) {
      LENS->SCENE.WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
      WidgetDestroy(OBJECT, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
PORT_C_ENTRY void *LensFlareDestroy(u8 *OBJECT, s16 DELETES) {
  LensFlare80167D9C *LENS = static_cast<LensFlare80167D9C *>(static_cast<void *>(OBJECT));
  if (DELETES > 0) {
    delete LENS;
  } else if (LENS != NULL) {
    LENS->~LensFlare80167D9C();
  }
  return OBJECT;
}
#endif
#pragma pop

/* tu file LensFlareNew */
#pragma push
// the (u32) index keeps the two sums of FLARE and OFFSET_IN apart
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#ifdef __MWERKS__
typedef struct Alloc167D9C { u8 x; } Alloc167D9C;
// a value of a parameter file, as a whole and as a number
typedef struct Rd { u8 data[0x20]; } Rd;
typedef struct F4 { f32 V; u8 PAD[0x1C]; } F4;

SceneWidget800DC430 *SceneWidgetCreateFromConfig(SceneWidget800DC430 *WIDGET, void *SOURCE, void *CONFIG);
void __ct__3StrFPCcRC5Alloc(StrRaw *STRING, char *TEXT, Alloc167D9C *ALLOCATOR);
void __dt__3StrFv(StrRaw *STRING, s32 DELETES);
#endif

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma force_active on
#ifdef __MWERKS__
// reads the pictures lens0 to lens15 of a flare and where on its line each one is
LensFlare80167D9C *LensFlareNew(LensFlare80167D9C *FLARE, struct ResIface *SOURCE, void *CONFIG) {
  Rd COUNT;
  F4 PLACE;
  char BUFFER[0x10];
  StrRaw KEY;
  StrRaw NAME;
  Alloc167D9C ALLOCATOR1;
  Alloc167D9C ALLOCATOR2;
  s32 OFFSET_IN, i;
  char *STRINGS;

  SceneWidgetCreateFromConfig(&FLARE->SCENE, SOURCE, CONFIG);
  FLARE->SCENE.WIDGET.VT = STATIC_VTABLE(lbl_8029DDF0);
  FLARE->PREVIOUS.z = K_0;
  FLARE->PREVIOUS.y = K_0;
  FLARE->PREVIOUS.x = K_0;
  FLARE->DRIFT.z = K_0;
  FLARE->DRIFT.y = K_0;
  FLARE->DRIFT.x = K_0;
  FLARE->OFFSET.z = K_0;
  FLARE->OFFSET.y = K_0;
  FLARE->OFFSET.x = K_0;
  __ct__3StrFPCcRC5Alloc(&KEY, "flareNum", &ALLOCATOR1);
  (*(void (*)(Rd *, void *, StrRaw *))&TexDbFind)(&COUNT, CONFIG, &KEY);
  __dt__3StrFv(&KEY, -1);
  // "lens%d" by its distance in the pool
  STRINGS = "sky0";
  for (i = 0, OFFSET_IN = 0; i < 16; i++, OFFSET_IN += sizeof(*FLARE->PARTS)) {
    sprintf(BUFFER, STRINGS + 0x2A, i);
    __ct__3StrFPCcRC5Alloc(&NAME, BUFFER, &ALLOCATOR2);
    *(Widget800E3540 **)((u8 *)FLARE + OFFSET_IN + PORT_OFFSET(LensFlare80167D9C, PARTS)) = LayoutFindPicture(SOURCE, &NAME);
    __dt__3StrFv(&NAME, -1);
    TexDbNextRow(CONFIG);
    (*(void (*)(F4 *, void *))&TexDbGetValue)(&PLACE, CONFIG);
    *(f32 *)((u8 *)FLARE + (u32)OFFSET_IN + PORT_OFFSET(LensFlare80167D9C, SCALE)) = PLACE.V;
  }
  FLARE->DRIFT.y = K_0;
  FLARE->DRIFT.x = K_0;
  FLARE->OFFSET.y = K_0;
  FLARE->OFFSET.x = K_0;
  return FLARE;
}
#else
LensFlare80167D9C::LensFlare80167D9C(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : SceneWidget800DC430(SOURCE, CONFIG), PARTS(), SCALE(), PREVIOUS(), DRIFT() {
  PREVIOUS = DRIFT = OFFSET = {K_0, K_0, K_0};
  port_texdb_value(CONFIG, "flareNum");
  for (s32 i = 0; i < 16; ++i) {
    char BUFFER[0x10];
    StrRaw NAME;
    sprintf(BUFFER, "lens%d", i);
    port_str_init(&NAME, BUFFER);
    PARTS[i] = LayoutFindPicture(SOURCE, &NAME);
    port_str_destroy(&NAME, -1);
    TexDbNextRow(CONFIG);
    SCALE[i] = TexDbGetValue(CONFIG).f;
  }
}

PORT_C_ENTRY LensFlare80167D9C *LensFlareNew(LensFlare80167D9C *LENS, ResIface *SOURCE, void *CONFIG) {
  return ::new (LENS) LensFlare80167D9C(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}

void LensFlare80167D9C::v0() {
  LensFlareUpdate(this);
}
#endif
#pragma pop
