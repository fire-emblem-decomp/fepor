#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

void FlagsClear(s32 *FLAGS, s32 BITS) {
  *FLAGS &= ~BITS;
}
