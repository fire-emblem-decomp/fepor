#ifndef GAME_BUILD_DESTRUCTION_WORK_H
#define GAME_BUILD_DESTRUCTION_WORK_H

#include "game/system/proc_view.h"
#include "game/map/current_map.h"

// map entries before and after the effect (inferred)

typedef struct BuildDestructionWork {
  s32 X;
  s32 Y;
  Ent8037554C *OLD_ENTRY;
  Ent8037554C *NEW_ENTRY;
  s32 FRAME;
} BuildDestructionWork;

PROC_VIEW(BuildDestructionProc, BuildDestructionWork)
#endif
