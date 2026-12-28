#ifndef GAME_BUILD_DOOR_CLOSE_WORK_H
#define GAME_BUILD_DOOR_CLOSE_WORK_H

#include "game/system/proc_view.h"
#include "game/map/current_map.h"

// map entry selected by the build event (inferred)

typedef struct BuildDoorCloseWork {
  Ent8037554C *ENTRY;
} BuildDoorCloseWork;

PROC_VIEW(BuildDoorCloseProc, BuildDoorCloseWork)
#endif
