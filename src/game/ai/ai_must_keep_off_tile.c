#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#pragma cplusplus on
#include "game/proto/ai_functions_apart.h"
extern "C" {
static inline u8 terrain_at(s8 X, s8 Y) { return lbl_802D49F8.terrain[X + Y * 64]; }
static inline bool is_goal(u8 TERRAIN) { return TERRAIN == TERRAIN_SEIZE || TERRAIN == TERRAIN_ARRIVE || TERRAIN == TERRAIN_ESCAPE || TERRAIN == TERRAIN_VISIT; }

// 1 for a tile the player has to get to, while the partner's units move. they don't stop there
bool AiMustKeepOffTile(s8 X, s8 Y) {
  if (lbl_8033A708.PHASE != FACTION_THIRD) {
    return false;
  }
  return is_goal(terrain_at(X, Y));
}
}
