#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_terrain_record.h"

// the sound of steps on this ground, what BattleActor keeps as FOOTSTEPS
s32 TerrainFootSound(const Terrain80167050 *TERRAIN) {
  return TERRAIN->FOOTSOUND;
}
