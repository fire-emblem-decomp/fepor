// one of the three who take part in a battle that is shown on the map, with its hp as the scene shows them
#ifndef GAME_BATTLE_SCENE_ENTRY_H
#define GAME_BATTLE_SCENE_ENTRY_H

#include "game/battle/battle_record.h"

typedef struct BattleSceneEntry {
  Battle8033AEACSide *SIDE;
  // the hp at the start and at most, the change by the last strike (below 0 for damage) and what is left
  f32 SHOWN_HP, MAX_HP, HP_CHANGE, HP;
} BattleSceneEntry;

#endif
