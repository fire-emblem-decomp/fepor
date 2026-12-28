#ifndef GAME_EASE_TYPES_H
#define GAME_EASE_TYPES_H

// how Ease goes from one value to another
typedef enum EaseType {
  EASE_LINEAR = 0,
  // starts slowly, with the second, third and fourth power of the time
  EASE_IN_2 = 1,
  EASE_IN_3 = 2,
  EASE_IN_4 = 3,
  // ends slowly
  EASE_OUT_2 = 4,
  EASE_OUT_3 = 5,
  EASE_OUT_4 = 6,
  // swings around the end value and comes to rest, the second one with swings that get shorter
  EASE_SWING = 7,
  EASE_SWING_LATE = 8,
  // the same but bounces off the end value
  EASE_BOUNCE = 9,
  // starts and ends slowly
  EASE_IN_OUT = 10,
  EASE_SINE_OUT = 11,
  EASE_SINE_IN = 12
} EaseType;

PORT_C_BEGIN
f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH);
PORT_C_END

#endif
