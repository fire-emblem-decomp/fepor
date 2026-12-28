#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_terrain_record.h"

// the dust of steps on this ground
s32 TerrainFootEffect(const Terrain80167050 *TERRAIN) {
  return TERRAIN->FOOTEFFECT;
}
