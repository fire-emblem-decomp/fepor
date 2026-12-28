#include "m2c/m2c_prelude.h"
#include "game/map/map_look.h"
#include "game/map/map_literals.h"
#include "game/gfx/light_fog.h"
#include "game/proto/map_functions.h"
#include "game/proto/GCamera.h"
#pragma force_active off
f32 SEED_BIAS_80045D7C(s32 VALUE) {
  return VALUE;
}
#pragma force_active on

#include "game/map/map_light.h"

void MapSetFog(Obj8037554C *MAP) {
  set_map_mist(MAP);
}
