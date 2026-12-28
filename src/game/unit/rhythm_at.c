#include "m2c/m2c_prelude.h"
#include "game/proto/rhythm_at.h"

#ifdef PORT_GAME_SDK
f64 sin(f64);
#endif

// the biorhythm of a person on a day, -1 to 1: a sine with a period of so many days. SHIFT is the unit's own, in tenths of a day
f32 RhythmAt(s32 DAY, s32 PHASE, u16 SHIFT, u8 PERIOD) {
  return sin((6.28318548f) * (f32)(DAY + SHIFT / 10 - PHASE) / (f32)PERIOD);
}
