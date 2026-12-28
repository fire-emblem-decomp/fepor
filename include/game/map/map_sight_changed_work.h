#ifndef GAME_MAP_SIGHT_CHANGED_WORK_H
#define GAME_MAP_SIGHT_CHANGED_WORK_H

#include "game/system/proc_view.h"

// field names follow use where known (inferred)

typedef struct MapSightChangedWork {
  u8 PAD30[0x30];
  s32 FRAME;
} MapSightChangedWork;

PROC_VIEW(MapSightChangedProc, MapSightChangedWork)
#endif
