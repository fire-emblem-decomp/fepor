#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions.h"

// takes the terrain bonuses off a side
void BattleSideClearTerrain(void *RECORD) {
  Battle8033AEACSide *SIDE = (Battle8033AEACSide *)RECORD;
  SIDE->TILE_DEFENSE = 0;
  SIDE->TILE_RESISTANCE = 0;
  SIDE->TILE_AVOID = 0;
}
