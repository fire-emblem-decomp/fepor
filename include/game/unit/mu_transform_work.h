#ifndef GAME_MU_TRANSFORM_WORK_H
#define GAME_MU_TRANSFORM_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef struct MuTransformWork {
  Unit802BB9C4 *UNIT;
  s32 SPEED;
  s32 TIME;
  u8 ANIMATE;
  u8 STARTED;
  u8 FAST;
} MuTransformWork;

PROC_VIEW(MuTransformProc, MuTransformWork)
#endif
