#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"

u64 AiFlagsTest(u64 *FLAGS, u64 MASK) {
  return *FLAGS & MASK;
}
