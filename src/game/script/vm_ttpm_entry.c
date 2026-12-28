#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/rock_routes.h"

// script call TTPMEntry, notes the way a rock can roll. gives its number for the rock, -1 when there is no place left
s32 vm_TTPMEntry(void *ROUTE) {
  s32 i;
  for (i = 0; i < 32; i++) {
    if (ROCK_ROUTES[i] == NULL) {
      ROCK_ROUTES[i] = ROUTE;
      goto end;
    }
  }
  i = -1;
end:
  return i;
}
