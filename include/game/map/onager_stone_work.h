#ifndef GAME_ONAGER_STONE_WORK_H
#define GAME_ONAGER_STONE_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"
#include "game/map/current_map.h"

// the stone of an onager: who shoots, the onager, the tiles and heights it flies from and to, for how many ticks and how far
typedef struct BuildStoneWork {
  Unit802BB9C4 *UNIT;
  Ent8037554C *ENTRY;
  s8 CURSOR_X;
  s8 CURSOR_Y;
  s8 FROM_X;
  s8 FROM_Y;
  s8 TO_X;
  s8 TO_Y;
  s16 DIRECTION;
  f32 FROM_Z;
  f32 TO_Z;
  s16 TICK;
  s16 DURATION;
  f32 DISTANCE;
} BuildStoneWork;

PROC_VIEW(BuildStoneProc, BuildStoneWork)
#endif
