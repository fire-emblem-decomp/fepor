#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/proto/layer.h"
#pragma cplusplus on
#ifdef __MWERKS__
extern "C" {
#endif
#include "game/widget/layer_functions.h"
#ifdef __MWERKS__
}
#endif
#include "game/widget/texdb_class_views.h"
#include "game/proto/widget.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
PORT_C_ENTRY u32 strlen(const char *TEXT);
#endif
#endif

extern "C" {
#ifdef PORT_GAME_SDK
f64 sin(f64 ANGLE);
#endif
#ifdef __MWERKS__
void StrResize(void *TEXT, u32 SIZE, u8 KEEPS);
#endif
extern char LAYER_STRINGS[];
extern const f32 lbl_80378218; // 1.8
extern const f32 lbl_8037821C; // -0.06
}

#define POS_KEY LAYER_STRINGS // "pos"
#define LAYER_CLASS (LAYER_STRINGS + 4) // "Layer"
#define DEFAULT_LAYER (LAYER_STRINGS + 0xA) // "default"
// what LAYER is for a layer itself, which lies in none
#define NO_LAYER -0x31
#define FOREVER 9999999

extern "C" {
#pragma force_active on

// shakes a layer from side to side for TICKS, -1 for ever. the shake dies away within half a second. a shake that lasts more than 999 ticks
// can't be replaced
void LayerShake(void *OBJECT, s32 TICKS, f32 POWER, f32 SPEED) {
  Layer800DC908 *LAYER = (Layer800DC908 *)OBJECT;

  if ((s32)LAYER->TIMER <= 999) {
    LAYER->AMPLITUDE = lbl_80378218 * POWER;
    if (TICKS != -1) {
      LAYER->AMPLITUDE_DELTA = lbl_8037821C * POWER;
    } else {
      TICKS = FOREVER;
      LAYER->AMPLITUDE_DELTA = 0.0f;
    }
    LAYER->PHASE_DELTA = SPEED;
    LAYER->TIMER = TICKS;
  }
}

// a tick of the shake (slot 6)
void LayerShakeUpdate(Layer800DC908 *LAYER) {
  if (LAYER->TIMER > 0) {
    LAYER->WAVE = LAYER->AMPLITUDE * (f32)sin(LAYER->PHASE);
    LAYER->PHASE += LAYER->PHASE_DELTA;
    LAYER->AMPLITUDE += LAYER->AMPLITUDE_DELTA;
    if (LAYER->AMPLITUDE < 0.0f) {
      LAYER->AMPLITUDE = 0.0f;
    }
    LAYER->TIMER--;
  }
}

void LayerSetIndex(void *OBJECT, s32 INDEX) {
  ((Layer800DC908 *)OBJECT)->INDEX = INDEX;
}

s32 LayerGetIndex(void *OBJECT) {
  return ((Layer800DC908 *)OBJECT)->INDEX;
}

// the update of a layer: OPACITY_TIMER counts down to 1, then OPACITY goes to 0 or 1
#ifdef __MWERKS__
// the same record with its virtual calls
struct LayerClass {
  u8 WIDGET[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
};

void LayerUpdate(void *OBJECT) {
  Layer800DC908 *LAYER = (Layer800DC908 *)OBJECT;
  if (LAYER->OPACITY_TIMER == 1) {
    LAYER->OPACITY = LAYER->OPACITY + LAYER->OPACITY_DELTA;
    if (LAYER->OPACITY >= 1.0f) {
      LAYER->OPACITY = 1.0f;
      LAYER->OPACITY_TIMER = 0;
    }
    if (LAYER->OPACITY <= 0.0f) {
      LAYER->OPACITY = 0.0f;
      LAYER->OPACITY_TIMER = 0;
    }
  }
  if (LAYER->OPACITY_TIMER > 1) {
    LAYER->OPACITY_TIMER--;
  }
  ((LayerClass *)LAYER)->v6();
}
#else
void LayerUpdate(void *OBJECT) {
  static_cast<Layer800DC908 *>(OBJECT)->Layer800DC908::v0();
}
#endif

// makes a layer from its entry in a layout file
#ifdef __MWERKS__
static inline const StrRaw *raw_of(const Str &TEXT) {
  return (const StrRaw *)&TEXT;
}

Layer800DC908 *LayerCreateFromConfig(Layer800DC908 *LAYER, struct ResIface *SOURCE, void *CONFIG, s32 INDEX) {
  CfgVal PLACE;

  WidgetCreateFromConfig(&LAYER->BASE, SOURCE, CONFIG);
  LAYER->BASE.VT = VTABLE_ADDRESS8028EBB8(LAYER_VTABLE);
  StrResize(&LAYER->BASE.LAYERNAME, 0U, 0);
  LAYER->BASE.LAYER = NO_LAYER;
  LAYER->BASE.F3C = 0;
  LAYER->INDEX = INDEX;
  PLACE = TexDbFind(CONFIG, Str(POS_KEY));
  LAYER->SIZE[0] = PLACE.w[0];
  LAYER->SIZE[1] = PLACE.w[1];
  LAYER->OPACITY = 1.0f;
  LAYER->OPACITY_DELTA = 0.0f;
  LAYER->OPACITY_TIMER = 0;
  LAYER->AMPLITUDE = 0.0f;
  LAYER->AMPLITUDE_DELTA = 0.0f;
  LAYER->PHASE_DELTA = 0.0f;
  LAYER->PHASE = 0.0f;
  LAYER->WAVE = 0.0f;
  LAYER->TIMER = 0;
  return LAYER;
}

// makes a layer with this name, for widgets whose layer the file doesn't have
Layer800DC908 *LayerCreate(Layer800DC908 *LAYER, struct ResIface *SOURCE, const StrRaw *NAME, s32 INDEX) {
  WidgetCreate(&LAYER->BASE, SOURCE, raw_of(Str(LAYER_CLASS)), NAME, raw_of(Str(DEFAULT_LAYER)));
  LAYER->BASE.VT = VTABLE_ADDRESS8028EBB8(LAYER_VTABLE);
  LAYER->BASE.LAYER = NO_LAYER;
  LAYER->BASE.F3C = 0;
  LAYER->INDEX = INDEX;
  LAYER->SIZE[1] = 0;
  LAYER->SIZE[0] = 0;
  LAYER->OPACITY = 1.0f;
  LAYER->OPACITY_DELTA = 0.0f;
  LAYER->AMPLITUDE = 0.0f;
  LAYER->AMPLITUDE_DELTA = 0.0f;
  LAYER->PHASE_DELTA = 0.0f;
  LAYER->PHASE = 0.0f;
  LAYER->WAVE = 0.0f;
  LAYER->TIMER = 0;
  return LAYER;
}
}
#else
}

static void init_layer(Layer800DC908 *LAYER, s32 INDEX) {
  LAYER->LAYER = NO_LAYER;
  LAYER->F3C = 0;
  LAYER->INDEX = INDEX;
  LAYER->AMPLITUDE = LAYER->PHASE_DELTA = LAYER->AMPLITUDE_DELTA = LAYER->PHASE = 0.0f;
  LAYER->TIMER = 0;
  LAYER->WAVE = 0.0f;
  LAYER->OPACITY = 1.0f;
  LAYER->OPACITY_DELTA = 0.0f;
  LAYER->OPACITY_TIMER = 0;
}

Layer800DC908::Layer800DC908(ResIface *SOURCE, Rec800C9A50 *CONFIG, s32 LAYER_INDEX)
  : Widget800DFFEC(SOURCE, CONFIG) {
  port_str_destroy(&LAYERNAME, -1);
  LAYERNAME = {};
  init_layer(this, LAYER_INDEX);
  CfgVal PLACE = port_texdb_value(CONFIG, POS_KEY);
  SIZE[0] = PLACE.w[0];
  SIZE[1] = PLACE.w[1];
}

PORT_C_ENTRY Layer800DC908 *LayerCreateFromConfig(Layer800DC908 *LAYER, ResIface *SOURCE, void *CONFIG, s32 INDEX) {
  return ::new (LAYER) Layer800DC908(SOURCE, static_cast<Rec800C9A50 *>(CONFIG), INDEX);
}

static StrRaw layer_text(const char *TEXT) {
  const u32 LENGTH = strlen(TEXT);
  const StrRaw VIEW = {LENGTH, LENGTH, const_cast<char *>(TEXT)};
  return VIEW;
}

Layer800DC908::Layer800DC908(ResIface *SOURCE, const StrRaw &LABEL, s32 LAYER_INDEX)
  : Widget800DFFEC(SOURCE, layer_text(LAYER_CLASS), LABEL, layer_text(DEFAULT_LAYER)) {
  init_layer(this, LAYER_INDEX);
  SIZE[0] = SIZE[1] = 0;
}

PORT_C_ENTRY Layer800DC908 *LayerCreate(Layer800DC908 *LAYER, ResIface *SOURCE, const StrRaw *NAME, s32 INDEX) {
  return ::new (LAYER) Layer800DC908(SOURCE, *NAME, INDEX);
}

void Layer800DC908::v0() {
  if (OPACITY_TIMER == 1) {
    OPACITY += OPACITY_DELTA;
    if (OPACITY >= 1.0f) {
      OPACITY = 1.0f;
      OPACITY_TIMER = 0;
    }
    if (OPACITY <= 0.0f) {
      OPACITY = 0.0f;
      OPACITY_TIMER = 0;
    }
  }
  if (OPACITY_TIMER > 1) {
    --OPACITY_TIMER;
  }
  v6();
}

void Layer800DC908::v6() {
  LayerShakeUpdate(this);
}
#endif
