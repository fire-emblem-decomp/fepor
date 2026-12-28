#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_BIAS_80045E48(s32 VALUE) {
  return VALUE;
}
#pragma force_active on
#include "game/map/map_light.h"

void MapSetLight(Obj8037554C *MAP) {
  set_map_light(MAP);
}
