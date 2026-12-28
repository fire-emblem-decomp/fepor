#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/rock_routes.h"

// script call TTPMInit, forgets the routes of the rocks
s32 vm_TTPMInit(void) {
  u32 i;
  for (i = 0; i < 32; i++) {
    ROCK_ROUTES[i] = 0;
  }
  return 1;
}
