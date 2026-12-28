#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/script_functions.h"

void *MapGetCurrent(void);
#include "game/map/map_record.h"

// script call _mf2. frees the map
s32 vm__mf2(void) {
  MapFree((Obj_8004141C *)MapGetCurrent());
  return 1;
}
