#ifndef GAME_MOVE_LIMIT_VIEW_WORK_H
#define GAME_MOVE_LIMIT_VIEW_WORK_H

#include "game/system/proc_view.h"

typedef struct MoveLimitViewWork {
  s32 TIMER;
  // how much of its tile a mark covers, from 0 to 1 while it opens
  f32 SIZE;
} MoveLimitViewWork;

PROC_VIEW(MoveLimitViewProc, MoveLimitViewWork)
#endif
