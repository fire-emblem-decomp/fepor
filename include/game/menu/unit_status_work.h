#ifndef GAME_UNIT_STATUS_WORK_H
#define GAME_UNIT_STATUS_WORK_H

#include "game/system/proc_view.h"
#include "game/menu/unit_status_display.h"

typedef struct UnitStatusWork {
  Disp8008A00C *DISPLAY;
  Unit802BB9C4 *UNIT;
  s32 FLAGS; // (inferred)
} UnitStatusWork;

PROC_VIEW(UnitStatusProc, UnitStatusWork)

#endif
