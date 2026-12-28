#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/port_rng_trace.h"

// where the biorhythm of a new unit starts: a day of the year, in tenths
void UnitRollRhythm(s16 *PHASE) {
  *PHASE = FEPOR_RNG_RANGE(3660, 0x80017634);
}
