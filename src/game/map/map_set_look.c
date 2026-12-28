#include "m2c/m2c_prelude.h"
#include "game/map/map_look.h"
#include "game/map/map_literals.h"
#include "game/proto/map_functions.h"
#include "game/proto/GCamera.h"
#include "game/proto/map_sight.h"
#include "game/proto/sound_manager.h"
#include "game/mtx.h"
#include "game/map/map_record.h"
#include "game/gfx/light_fog.h"
#pragma force_active off
f32 SEED_BIAS_80040F6C(s32 VALUE) {
  return VALUE;
}
#pragma force_active on

#include "game/map/map_light.h"

// the whole look of the map: weather, fog of war, light and mist
void MapSetLook(Obj8037554C *MAP) {
  set_map_look(MAP);
}
