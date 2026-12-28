#ifndef GAME_UNIT_SIGHT_CHANGED_WORK_H
#define GAME_UNIT_SIGHT_CHANGED_WORK_H

#include "game/system/proc_view.h"

// field names follow use where known (inferred)

typedef struct UnitSightChangedWork {
  u8 PAD30[0x30];
  s32 ALPHA;
} UnitSightChangedWork;

PROC_VIEW(UnitSightChangedProc, UnitSightChangedWork)
#endif
