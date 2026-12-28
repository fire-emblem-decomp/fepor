#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/port_rng_trace.h"
#include "game/system/random_step.h"

// whether a chance in percent comes true, by one number
u8 RollPercent(s32 CHANCE) {
  u16 NUMBER;
  FEPOR_RNG_CALLED(0x8000CF90, CHANCE);
  NUMBER = next_random();
  return (NUMBER * 100) / 65536 < CHANCE;
}
