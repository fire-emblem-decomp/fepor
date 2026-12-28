#ifndef GAME_MAP_EFFECT_WORK_H
#define GAME_MAP_EFFECT_WORK_H

#include "game/system/proc_view.h"
#include "game/battle/battle_record.h"
#include "game/map/current_map.h"

struct BattleSceneEntry;

// the bits of FLAGS
// the camera has gone to the target, or doesn't have to
#define MAP_EFFECT_AT_TARGET 0x1
// CALLBACK has run
#define MAP_EFFECT_APPLIED 0x4

// something that is shown on the map between a unit and its target, or for one of them: an item, a staff, a song, a siege weapon, poison
// and the like. the scripts are in map_effect_scripts.h
typedef struct MapEffectWork {
  Battle8033AEACSide **ATTACKER;
  union {
    Battle8033AEACSide **DEFENDER;
    struct BattleSceneEntry *DEFENDER_ENTRY;
  };
  Unit802BB9C4 *ATTACKER_UNIT;
  Unit802BB9C4 *DEFENDER_UNIT;
  u8 FLAGS;
  // the id of the effect, the one of the item when a function gives none
  char NAME[0x15];
  // the strike in the log of the battle
  s16 LOG_INDEX;
  // changes the units at the moment the effect hits, called once
  void (*CALLBACK)(void *);
  // the siege weapon that shoots. E_RoundFX and E_WarpFX keep their variant and coordinates
  union {
    Ent8037554C *ENTRY;
    struct {
      u8 VARIANT;
      s8 X;
      s8 Y;
    } OPTIONS;
  } TAIL;
  // the rest is for the siege weapon: where its shot flies from and to, for how many ticks and how far
  s16 DIRECTION;
  s8 CURSOR_X;
  s8 CURSOR_Y;
  s8 FROM_X;
  s8 FROM_Y;
  s8 TO_X;
  s8 TO_Y;
  s16 TICK;
  s16 DURATION;
  f32 DISTANCE;
} MapEffectWork;

PROC_VIEW(MapEffectProc, MapEffectWork)
PORT_LAYOUT(MapEffectWorkSizeCheck, sizeof(MapEffectWork) == 0x40)
#endif
