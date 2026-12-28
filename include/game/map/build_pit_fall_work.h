#ifndef GAME_BUILD_PIT_FALL_WORK_H
#define GAME_BUILD_PIT_FALL_WORK_H

#include "game/system/proc_view.h"
#include "game/map/current_map.h"

// map entry selected by the build event (inferred)

typedef struct BuildPitFallWork {
  Ent8037554C *ENTRY;
} BuildPitFallWork;

PROC_VIEW(BuildPitFallProc, BuildPitFallWork)
#endif
