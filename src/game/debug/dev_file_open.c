#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"

// fopen, no file is ever there
void *DevFileOpen(void *NAME, void *MODE) {
  return 0;
}
