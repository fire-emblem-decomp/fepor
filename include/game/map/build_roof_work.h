#ifndef GAME_BUILD_ROOF_WORK_H
#define GAME_BUILD_ROOF_WORK_H

#include "game/system/proc_view.h"
#include "game/map/current_map.h"

typedef struct BuildRoofWork {
  Ent8037554C *ITEMS[8];
  s32 COUNT;
  s32 TIMER;
} BuildRoofWork;

PROC_VIEW(BuildRoofProc, BuildRoofWork)
#endif
