#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_terrain_record.h"

// not 0 for a battle inside a building, which has no sky
s32 TerrainIsRoom(const Terrain80167050 *TERRAIN) {
  return TERRAIN->ROOMFLAG;
}
