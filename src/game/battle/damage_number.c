#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/widget_functions.h"
#include "game/battle/damage_number_vtbl.h"
#include "game/proto/texture_cells.h"
#include "game/widget/layout_items.h"
#include "game/widget/layer_functions.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#include "game/widget/res_iface.h"
#ifdef PORT_GAME_SDK
PORT_C_ENTRY int strcmp(const char *, const char *);
PORT_C_ENTRY int sprintf(char *, const char *, ...);
#endif
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/widget_and_panel_vtbl.h"
#include "game/battle/gauge_effect.h"
#include "game/map/mu_effect_work.h"
#include "game/proto/damage_number.h"
#include "game/proto/tex_db.h"
#include "game/proto/mu_effect.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027E188(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "EID_GAUGE";
  P[5] = "texName";
  P[6] = "base";
  P[7] = "num";
  P[8] = "kerning";
  P[9] = "left";
  P[10] = "Picture";
  P[11] = "string compare: pos > len\012";
  P[12] = "basic_string::assign pos out of range";
  P[13] = "string constructor: n > max_size\012";
  P[14] = "basic_string::length error.  Resizing out of range\012";
  P[15] = "Memory allocation failure";
  P[16] = "basic_string::replace pos out of range\012";
  P[17] = "basic_string::length error\012";
}

/* tu file NumberShowEffects */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#include "game/strraw.h"

#pragma force_active on
// a blow without damage: only the effects of skills appear, a little below the number
PORT_C_ENTRY void NumberShowEffects(Number8012421C *NUMBER, GaugeEffectList *EFFECTS) {
    s32 i;
    MuEffectProc *EFFECT;

    for (i = 0; i < EFFECTS->COUNT; i++) {
        EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStartFlat(StrChars(&EFFECTS->ITEMS[i]), 4));
        MuEffectSetPosition(EFFECT, NUMBER_POS(NUMBER)->X, NUMBER_POS(NUMBER)->Y + 0xC, NUMBER_POS(NUMBER)->F44 + 1);
        EFFECT->W.DATA->DEPTH = (s16) (NUMBER_POS(NUMBER)->F44 + 1);
        EFFECT->W.DATA->SCALE = (0.0500000007f);
        EFFECT->W.DATA->ROT[0] = (-90.0f);
    }
}
#pragma pop

/* tu file NumberShake */
#pragma push
static inline void *start_effect(Number8012421C *NUMBER, void *NAME) {
  void *EFFECT = MuEffectStartFlat(NAME, 4U);
  MuEffectSetPosition(EFFECT, NUMBER_POS(NUMBER)->X, NUMBER_POS(NUMBER)->Y, NUMBER_POS(NUMBER)->F44 + 1);
  ((MuEffectProc *)EFFECT)->W.DATA->DEPTH = (s16) (NUMBER_POS(NUMBER)->F44 + 1);
  return EFFECT;
}

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma force_active on
// shakes the number after a blow and plays the effects of skills on it, or a plain one when there are none
PORT_C_ENTRY void NumberShake(Number8012421C *NUMBER, GaugeEffectList *EFFECTS, f32 POWER, f32 SPEED, s32 TICKS) {
  s32 i;
  MuEffectProc *EFFECT;

  NUMBER->SHAKE_POWER = (1.79999995f) * POWER;
  NUMBER->SHAKE_FADE = (-0.0599999987f) * POWER;
  NUMBER->SHAKE_SPEED = SPEED;
  NUMBER->SHAKE_TICKS = TICKS;
  if ((u32)EFFECTS->COUNT == 0) {
    EFFECT = (MuEffectProc *)start_effect(NUMBER, ((u8 *)"EID_GAUGE"));
    EFFECT->W.DATA->SCALE = (0.100000001f);
    return;
  }
  for (i = 0; i < EFFECTS->COUNT; i++) {
    EFFECT = (MuEffectProc *)start_effect(NUMBER, StrChars(&EFFECTS->ITEMS[i]));
    EFFECT->W.DATA->SCALE = (0.0500000007f);
    EFFECT->W.DATA->ROT[0] = (-90.0f);
  }
}
#pragma pop

/* tu file NumberShakeUpdate */
#pragma push
// note: 0.0f is a literal ((0.0f)); the extern version schedules differently, so this links only with its whole tu

#ifdef PORT_GAME_SDK
double sin(double);
#endif

#pragma force_active on
// one tick of the shake, up and down less than sideways and weaker with each tick
PORT_C_ENTRY void NumberShakeUpdate(Number8012421C *NUMBER) {
  if (NUMBER->SHAKE_TICKS > 0) {
    NUMBER->SHIFT_X = NUMBER->SHAKE_POWER * (f32)sin(NUMBER->SHAKE_PHASE);
    {
      f32 WAVE = sin((5.0f) + NUMBER->SHAKE_PHASE);
      NUMBER->SHIFT_Y = (0.40000000000000002) * (NUMBER->SHAKE_POWER * WAVE);
    }
    NUMBER->SHAKE_PHASE += NUMBER->SHAKE_SPEED;
    NUMBER->SHAKE_POWER += NUMBER->SHAKE_FADE;
    if (NUMBER->SHAKE_POWER < 0.0f) {
      NUMBER->SHAKE_POWER = 0.0f;
    }
    NUMBER->SHAKE_TICKS--;
  }
}
#pragma pop

/* tu file NumberScaleTo */
#pragma push
#pragma force_active on
void NumberScaleTo(void *OBJECT, f32 SCALE, f32 STEP) {
    Number8012421C *NUMBER = (Number8012421C *)OBJECT;
    NUMBER->TARGET_SCALE = SCALE;
    NUMBER->STEP = STEP;
}
#pragma pop

/* tu file NumberSetValue */
#pragma push
#pragma force_active on
void NumberSetValue(void *OBJECT, s32 VALUE) {
    Number8012421C *NUMBER = (Number8012421C *)OBJECT;
#ifndef __MWERKS__
    // a host layout lookup can miss
    if (NUMBER == NULL) return;
#endif
    NUMBER->VALUE = VALUE;
}
#pragma pop

/* tu file NumberDraw */
#pragma push
#pragma cplusplus on
#include "game/str.h"

extern "C" {
char *itoa(s32 VALUE, char *TEXT, s32 BASE);
}

#pragma use_lmw_stmw on
static inline void draw_digit_scaled(Number8012421C *NUMBER, sptr CONTEXT, s32 DIGIT, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 ALPHA) {
  TextureDrawCellSized(NUMBER->TEXTURE, (void *)CONTEXT, DIGIT, X, Y, NUMBER_POS(NUMBER)->F44, WIDTH, HEIGHT,
              NUMBER_POS(NUMBER)->UR, NUMBER_POS(NUMBER)->UG, NUMBER_POS(NUMBER)->UB, ALPHA, 0);
}
static inline void draw_digit(Number8012421C *NUMBER, sptr CONTEXT, s32 DIGIT, s32 X, s32 Y, s32 ALPHA) {
  TextureDrawCell(NUMBER->TEXTURE, (void *)CONTEXT, DIGIT, X, Y, NUMBER_POS(NUMBER)->F44,
              NUMBER_POS(NUMBER)->UR, NUMBER_POS(NUMBER)->UG, NUMBER_POS(NUMBER)->UB, ALPHA, 0);
}
// from the last digit to the first, X is the right end of the number. this one shakes and grows
static inline void draw_from_right(Number8012421C *NUMBER, s32 CONTEXT) {
  s32 i;
  s32 X;
  char BUFFER[0x24];
  s32 Y;
  s32 WIDTH;
  s32 HEIGHT;
  s32 ALPHA;
  void *LAYER;
  Str DIGITS(itoa(NUMBER->VALUE, BUFFER, 0xA));
  LAYER = NUMBER_WIDGET(NUMBER)->LAYERRES;
  X = ((Layer800DC908 *)LAYER)->WAVE + (NUMBER_POS(NUMBER)->X + ((Layer800DC908 *)LAYER)->SIZE[0]);
  Y = NUMBER_POS(NUMBER)->Y + ((Layer800DC908 *)LAYER)->SIZE[1];
  WIDTH = NUMBER->SCALE * TextureGetCellWidth(NUMBER->TEXTURE);
  HEIGHT = NUMBER->SCALE * TextureGetCellHeight(NUMBER->TEXTURE);
  X += (s32)NUMBER->SHIFT_X;
  Y += (s32)NUMBER->SHIFT_Y;
  Y -= HEIGHT - TextureGetCellHeight(NUMBER->TEXTURE);
  i = (s32)DIGITS.a - 1;
  ALPHA = ((Layer800DC908 *)NUMBER_WIDGET(NUMBER)->LAYERRES)->OPACITY * NUMBER_POS(NUMBER)->UA;
  for (; i >= 0; i--) {
    draw_digit_scaled(NUMBER, CONTEXT, *StrGetChar(&DIGITS, i) - '0', X, Y, WIDTH, HEIGHT, ALPHA);
    X -= WIDTH + NUMBER->KERNING;
  }
}

static inline void draw_from_left(Number8012421C *NUMBER, s32 CONTEXT) {
  s32 i;
  void *LAYER;
  char BUFFER[0x24];
  s32 COUNT;
  s32 X;
  s32 Y;
  s32 ALPHA;
  Str DIGITS(itoa(NUMBER->VALUE, BUFFER, 0xA));
  LAYER = NUMBER_WIDGET(NUMBER)->LAYERRES;
  X = ((Layer800DC908 *)LAYER)->WAVE + (NUMBER_POS(NUMBER)->X + ((Layer800DC908 *)LAYER)->SIZE[0]);
  Y = NUMBER_POS(NUMBER)->Y + ((Layer800DC908 *)LAYER)->SIZE[1];
  ALPHA = ((Layer800DC908 *)LAYER)->OPACITY * NUMBER_POS(NUMBER)->UA;
  COUNT = DIGITS.a;
  for (i = 0; i < COUNT; i++) {
    draw_digit(NUMBER, CONTEXT, *StrGetChar(&DIGITS, i) - '0', X, Y, ALPHA);
    X = NUMBER->KERNING + (TextureGetCellWidth(NUMBER->TEXTURE) + X);
  }
}

#pragma force_active on
// the draw slot
#ifdef __MWERKS__
extern "C" void NumberDraw(Number8012421C *NUMBER, s32 CONTEXT) {
  if (NUMBER->LEFT == 0) {
    draw_from_right(NUMBER, CONTEXT);
  } else {
    draw_from_left(NUMBER, CONTEXT);
  }
}
#else
PORT_C_ENTRY void NumberDraw(void *OBJECT, sptr CONTEXT) {
  static_cast<Number8012421C *>(OBJECT)->Number8012421C::v3((void *)CONTEXT);
}
#endif
#pragma pop

/* tu file NumberUpdate */
#pragma push
#pragma cplusplus on
extern "C" {
#ifdef __MWERKS__
// the vtable of the class, for the slot of the shake
struct NumberSlots {
  u8 WIDGET[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
};
#endif

#pragma push
#pragma force_active on
// the update slot
#ifdef __MWERKS__
void NumberUpdate(Number8012421C *NUMBER) {
  ((NumberSlots *)NUMBER)->v12();
  if (NUMBER->SCALE < NUMBER->TARGET_SCALE) {
    NUMBER->SCALE += NUMBER->STEP;
    if (NUMBER->SCALE >= NUMBER->TARGET_SCALE) NUMBER->SCALE = NUMBER->TARGET_SCALE;
  } else if (NUMBER->SCALE > NUMBER->TARGET_SCALE) {
    NUMBER->SCALE -= NUMBER->STEP;
    if (NUMBER->SCALE <= NUMBER->TARGET_SCALE) NUMBER->SCALE = NUMBER->TARGET_SCALE;
  }
}
#else
void NumberUpdate(Number8012421C *NUMBER) {
  NUMBER->Number8012421C::v0();
}
#endif
#pragma pop
}
#pragma pop

/* tu file NumberConstruct */
#pragma push
/* tu file NumberConstruct */
#pragma push
#pragma cplusplus on
#include "game/proto/widget_functions.h"

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
}

static inline void assign8012421C(Str *STRING, const char *WORD) {
  StrAssignChars(STRING, (sptr)WORD, strlen(WORD));
}
static inline s32 compare8012421C(Str *STRING, u32 START, u32 LENGTH, const char *WORD, u32 WORD_LENGTH) {
  return StrCompare(STRING, START, LENGTH, WORD, WORD_LENGTH);
}
static inline bool equal8012421C(Str *STRING, const char *WORD) {
  return compare8012421C(STRING, 0, STRING->a, WORD, strlen(WORD)) == 0;
}

typedef struct Val8012421C {
  union {
    char s[0x20];
    s32 i;
  };
} Val8012421C;

extern "C" {
#include "game/widget/placed_widget.h"
void *LayoutFindTexture(void *LAYOUT, Str *NAME);
}

#pragma opt_common_subs off
#pragma force_active on
extern "C" {
// the constructor, CONFIG is the entry of the layout file
#ifdef __MWERKS__
#define CONFIG_VALUE(KEY) (*(Val8012421C (*)(void *, const Str &))&TexDbFind)(CONFIG, Str(KEY))
void *NumberConstruct(Number8012421C *NUMBER, void *SOURCE, void *CONFIG) {
  void *LAYOUT;
  PlacedWidgetConstruct(&NUMBER->BASE, SOURCE, CONFIG);
  NUMBER->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_8029A2B8);
  NUMBER->TEXTURE_NAME.size = 0;
  NUMBER->TEXTURE_NAME.cap = 0;
  NUMBER->TEXTURE_NAME.data = 0;
  NUMBER->TEXTURE_NAME.cap = 0;
  LAYOUT = NUMBER->BASE.BASE.RES;
  {
    // nothing fills this one
    Str TEXTURE_NAME;
    Str ALIGNMENT;
    assign8012421C((Str *)&NUMBER->TEXTURE_NAME, CONFIG_VALUE("texName").s);
    assign8012421C(&ALIGNMENT, CONFIG_VALUE("base").s);
    NUMBER->VALUE = CONFIG_VALUE("num").i;
    NUMBER->SCALE = (1.0f);
    NUMBER->TARGET_SCALE = (1.0f);
    NUMBER->STEP = (0.0f);
    NUMBER->SHAKE_POWER = (0.0f);
    NUMBER->SHAKE_FADE = (0.0f);
    NUMBER->SHAKE_SPEED = (0.0f);
    NUMBER->SHAKE_PHASE = (0.0f);
    NUMBER->SHIFT_X = (0.0f);
    NUMBER->SHIFT_Y = (0.0f);
    NUMBER->SHAKE_TICKS = 0;
    NUMBER->KERNING = CONFIG_VALUE("kerning").i;
    if (equal8012421C(&ALIGNMENT, "left")) {
      NUMBER->LEFT = 1;
    } else {
      NUMBER->LEFT = 0;
    }
    NUMBER->TEXTURE = LayoutFindTexture(LAYOUT, (Str *)&NUMBER->TEXTURE_NAME);
  }
  return NUMBER;
}
#undef CONFIG_VALUE
#else
Number8012421C::Number8012421C(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800E3540(SOURCE, CONFIG), TEXTURE_NAME(), TEXTURE(NULL), LEFT(0), VALUE(0),
    SCALE(1.0f), TARGET_SCALE(1.0f), STEP(0.0f), SHAKE_POWER(0.0f), SHAKE_SPEED(0.0f), SHAKE_FADE(0.0f), SHAKE_PHASE(0.0f),
    SHIFT_X(0.0f), SHIFT_Y(0.0f), SHAKE_TICKS(0), KERNING(0) {
  port_str_init(&TEXTURE_NAME, port_texdb_value(CONFIG, "texName").s);
  LEFT = strcmp(port_texdb_value(CONFIG, "base").s, "left") == 0;
  VALUE = port_texdb_value(CONFIG, "num").i;
  KERNING = port_texdb_value(CONFIG, "kerning").i;
  if (SOURCE != NULL) TEXTURE = static_cast<Widget800E4084 *>(SOURCE->v2("Texture", TEXTURE_NAME.data));
}

Number8012421C::~Number8012421C() {
  port_str_destroy(&TEXTURE_NAME, -1);
}

void Number8012421C::v0() {
  v12();
  if (SCALE < TARGET_SCALE) {
    SCALE += STEP;
    if (SCALE > TARGET_SCALE) SCALE = TARGET_SCALE;
  } else if (SCALE > TARGET_SCALE) {
    SCALE -= STEP;
    if (SCALE < TARGET_SCALE) SCALE = TARGET_SCALE;
  }
}

void Number8012421C::v12() {
  NumberShakeUpdate(this);
}

void Number8012421C::v3(void *CONTEXT) {
  const Layer800DC908 *LAYER_WIDGET = static_cast<const Layer800DC908 *>(LAYERRES);
  if (TEXTURE == NULL || LAYER_WIDGET == NULL) return;
  char BUFFER[36];
  sprintf(BUFFER, "%d", VALUE);
  const s32 LENGTH = strlen(BUFFER);
  const s32 WIDTH = LEFT ? TEXTURE->CELLW : (s32)(SCALE * TEXTURE->CELLW);
  const s32 HEIGHT = LEFT ? TEXTURE->CELLH : (s32)(SCALE * TEXTURE->CELLH);
  const s32 ALPHA = LAYER_WIDGET->OPACITY * (u8)A;
  s32 X_OUT = X + LAYER_WIDGET->SIZE[0] + LAYER_WIDGET->WAVE + (LEFT ? 0 : (s32)SHIFT_X);
  const s32 Y_OUT = Y + LAYER_WIDGET->SIZE[1] + (LEFT ? 0 : (s32)SHIFT_Y) - (HEIGHT - TEXTURE->CELLH);
  for (s32 i = 0; i < LENGTH; ++i) {
    const s32 INDEX = LEFT ? i : LENGTH - 1 - i;
    TextureDrawCellSized(TEXTURE, CONTEXT, BUFFER[INDEX] - '0', X_OUT, Y_OUT, F44,
      WIDTH, HEIGHT, R, G, B, ALPHA, 0);
    X_OUT += LEFT ? WIDTH + KERNING : -(WIDTH + KERNING);
  }
}

void *NumberConstruct(void *STORAGE, void *SOURCE, void *CONFIG) {
  return ::new (STORAGE) Number8012421C(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
}
#pragma pop
#pragma pop

#include "game/proto/damage_number_slots.h"
