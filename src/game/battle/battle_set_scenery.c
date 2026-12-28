#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/map/map_look.h"
#include "game/proto/battle_functions.h"
#include "game/proto/battle_scenery.h"

// looks up the battle scene for the terrain the target stands on, and the sky. a unit that acts alone has its own terrain
void BattleSetScenery(Battle8033AEAC *BATTLE) {
  const Battle8033AEACSide *SIDE;
  Tbl8037548C *TERRAIN;

  if (BATTLE->flags & BATTLE_ONE_SIDE) {
    SIDE = &BATTLE->sides[0];
  } else {
    SIDE = &BATTLE->sides[1];
  }
  TERRAIN = SIDE->TERRAIN;
  if (TERRAIN == NULL) {
    BATTLE->name = NULL;
  } else {
    BATTLE->name = BattleSceneryForTerrain(BATTLE_TERRAIN_ARG(TERRAIN), lbl_8033A708.NAME, 0);
  }
  BATTLE->name2 = (char *)BattleSkyForWeather(MAP_WEATHER);
  BATTLE->SKY = MAP_WEATHER;
}
