#ifndef GAME_ON_BT_SEQ_WORK_H
#define GAME_ON_BT_SEQ_WORK_H

#include "game/system/proc_view.h"
#include "game/map/current_map.h"
#include "game/battle/battle_scene_entry.h"

// what the battle is shown for
typedef enum BattleSequenceMode {
  BATTLE_SEQUENCE_UNITS,
  // the target is a wall or a door, a BUILDING of the map
  BATTLE_SEQUENCE_BUILDING,
  // a part of an event, without the hp window, the numbers and the camera
  BATTLE_SEQUENCE_EVENT
} BattleSequenceMode;

typedef struct BattleSequenceWork {
  Ent8037554C *BUILDING;
  u8 MODE;
  u8 PAD35[0x3];
  BattleSceneEntry *ATTACKER;
  BattleSceneEntry *DEFENDER;
  // the script has come to its end
  u8 FINISHED;
  // how many strikes the turn still has
  s8 STRIKES;
  // how many animations this turn has taken
  u8 TRIES;
  // an animation has a mark where the target dodges and one where the blow lands. 0 again when both have passed
  s8 MARKS;
  // the animation of the attacker (UnitAnimationId)
  s16 ANIMATION;
  // the place of the strike in the log of the battle
  s16 ACTION;
} BattleSequenceWork;

PROC_VIEW(BattleSequenceProc, BattleSequenceWork)
#endif
