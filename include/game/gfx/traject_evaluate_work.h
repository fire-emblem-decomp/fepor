#ifndef GAME_TRAJECT_EVALUATE_WORK_H
#define GAME_TRAJECT_EVALUATE_WORK_H

#include "game/system/proc_view.h"

struct TrajectProc;

typedef struct TrajectEvaluateWork {
  struct TrajectProc *TRAIL;
} TrajectEvaluateWork;

PROC_VIEW(TrajectEvaluateProc, TrajectEvaluateWork)
PORT_LAYOUT(TrajectEvaluateWorkLayout,
  PORT_OFFSET(TrajectEvaluateProc, W.TRAIL) == 0x30)

#endif
