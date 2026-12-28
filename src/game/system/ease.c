#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/ease_types.h"
#ifdef PORT_GAME_SDK
f64 cos(f64);
f64 sin(f64);
#endif
extern const f32 lbl_80376E7C;
#define K_4 lbl_80376E7C
extern const f32 lbl_80376E80;
#define K_PI lbl_80376E80
extern const f32 lbl_80376E84;
#define K_15 lbl_80376E84
extern const f32 lbl_80376E88;
#define K_40 lbl_80376E88
extern const f32 lbl_80376E8C;
#define K_1 lbl_80376E8C
extern const f32 lbl_80376E90;
#define K_0_5 lbl_80376E90
extern const f32 lbl_80376E94;
#define K_PI_2 lbl_80376E94

static inline f32 difference(f32 X, f32 Y) { return X - Y; }

static inline f32 product(f32 X, f32 Y) { return X * Y; }

static inline f32 linear(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  return FROM + (TIME * (TO - FROM)) / LENGTH;
}

static inline f32 starts_slowly(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  return FROM + ((TIME * TIME) * (TO - FROM)) / (LENGTH * LENGTH);
}

static inline f32 starts_slowly3(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  return FROM + ((TIME * (TIME * TIME)) * (TO - FROM)) / (LENGTH * (LENGTH * LENGTH));
}

static inline f32 starts_slowly4(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  return FROM + ((TIME * (TIME * (TIME * TIME))) * (TO - FROM)) / (LENGTH * (LENGTH * (LENGTH * LENGTH)));
}

static inline f32 swings(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  f32 WAVE;
  WAVE = cos(K_4 * (K_PI * (TIME / LENGTH)));
  return TO - ((LENGTH - TIME) * ((LENGTH - TIME) * product(TO - FROM, WAVE))) / (LENGTH * LENGTH);
}

static inline f32 swings_late(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  f32 WAVE;
  WAVE = cos((K_4 * (K_PI * ((TIME * TIME) / LENGTH))) / K_15);
  return TO - ((LENGTH - TIME) * ((LENGTH - TIME) * product(TO - FROM, WAVE))) / (LENGTH * LENGTH);
}

static inline f32 ends_slowly(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  return (FROM + (TO - FROM)) - product((LENGTH - TIME) * (LENGTH - TIME), TO - FROM) / (LENGTH * LENGTH);
}

static inline f32 ends_slowly3(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  TO -= FROM;
  TIME = LENGTH - TIME;
  return (FROM + TO) - product((TIME * (TIME * TIME)), TO) / (LENGTH * (LENGTH * LENGTH));
}

static inline f32 ends_slowly4(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  TO -= FROM;
  TIME = LENGTH - TIME;
  return (FROM + TO) - product((TIME * (TIME * (TIME * TIME))), TO) / (LENGTH * (LENGTH * (LENGTH * LENGTH)));
}

static inline f32 bounces(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  f32 WAVE;
  WAVE = cos((K_4 * (K_PI * ((TIME * TIME) / LENGTH))) / K_40);
  WAVE = ((LENGTH - TIME) * product(LENGTH - TIME, WAVE)) / (LENGTH * LENGTH);
  if (WAVE < 0.0f) {
    WAVE = -WAVE;
  }
  return -((WAVE * (TO - FROM)) - TO);
}

static inline f32 both_ends(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  f32 WAVE;
  f32 DELTA;
  WAVE = cos((K_PI * TIME) / LENGTH);
  DELTA = TO;
  DELTA -= FROM;
  WAVE = K_1 - WAVE;
  WAVE = product(DELTA, WAVE);
  return WAVE * K_0_5 + FROM;
}

static inline f32 sine_out(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  return ((TO - FROM) * (f32)sin((K_PI_2 * TIME) / LENGTH)) + FROM;
}

static inline f32 sine_in(f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  f32 WAVE = cos((K_PI_2 * TIME) / LENGTH);
  return ((TO - FROM) * difference(K_1, WAVE)) + FROM;
}

// a value on its way from FROM to TO, at TIME of LENGTH. TYPE is an EaseType
f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH) {
  if (0.0f == LENGTH) {
    return TO;
  }
  switch (TYPE) {
  case EASE_LINEAR:
    return linear(FROM, TO, TIME, LENGTH);
  case EASE_IN_2:
    return starts_slowly(FROM, TO, TIME, LENGTH);
  case EASE_IN_3:
    return starts_slowly3(FROM, TO, TIME, LENGTH);
  case EASE_IN_4:
    return starts_slowly4(FROM, TO, TIME, LENGTH);
  case EASE_SWING:
    return swings(FROM, TO, TIME, LENGTH);
  case EASE_SWING_LATE:
    return swings_late(FROM, TO, TIME, LENGTH);
  case EASE_OUT_2:
    return ends_slowly(FROM, TO, TIME, LENGTH);
  case EASE_OUT_3:
    return ends_slowly3(FROM, TO, TIME, LENGTH);
  case EASE_OUT_4:
    return ends_slowly4(FROM, TO, TIME, LENGTH);
  case EASE_BOUNCE:
    return bounces(FROM, TO, TIME, LENGTH);
  case EASE_IN_OUT:
    return both_ends(FROM, TO, TIME, LENGTH);
  case EASE_SINE_OUT:
    return sine_out(FROM, TO, TIME, LENGTH);
  case EASE_SINE_IN:
    return sine_in(FROM, TO, TIME, LENGTH);
  default:
    return 0.0f;
  }
}
