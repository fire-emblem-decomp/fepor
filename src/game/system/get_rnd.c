#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/port_rng_trace.h"
#include "game/system/random_step.h"

// script call GetRnd, a number from 0 up to the argument, which it never reaches
s32 GetRnd(s32 arg0) {
  u16 NUMBER;

  FEPOR_RNG_CALLED(0x8000D00C, arg0);
  NUMBER = next_random();
  return (arg0 * NUMBER) / 0x10000;
}
