#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/port_rng_trace.h"
#include "game/system/random_step.h"

static inline s32 random_percent(void) {
  return (next_random() * 100) / 65536;
}

// whether a chance in percent comes true, by the average of two numbers: likely things get likelier and unlikely ones rarer. for
// blows that may miss
u8 RollAverage(s32 CHANCE) {
  s32 SUM = random_percent();
  FEPOR_RNG_CALLED(0x8000CEB0, CHANCE);
  SUM += random_percent();
  return SUM / 2 < CHANCE;
}
