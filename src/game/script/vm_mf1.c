#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/map_functions.h"

u8 MapIsLoaded();

// script call _mf1. gets a map ready to be freed. returns 0 when there is none
s32 vm__mf1(void) {
  if (MapIsLoaded() == 0) {
    return 0;
  }
  MapViewClose();
  return 1;
}
