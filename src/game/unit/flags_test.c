#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

u32 FlagsTest(s32 *FLAGS, s32 BITS) {
  return *FLAGS & BITS;
}
