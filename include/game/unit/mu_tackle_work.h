#ifndef GAME_MU_TACKLE_WORK_H
#define GAME_MU_TACKLE_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef s32 (*MuTackleCallback)(void *);

typedef struct MuTackleWork {
  Unit802BB9C4 *ACTOR;
  Unit802BB9C4 *TARGET;
  s8 X0;
  s8 Y0;
  s8 X1;
  s8 Y1;
  f32 TIME;
  MuTackleCallback COMPLETE;
  void *ARG;
  u8 STARTED;
  u8 FINISHED;
} MuTackleWork;

PROC_VIEW(MuTackleProc, MuTackleWork)
#endif
