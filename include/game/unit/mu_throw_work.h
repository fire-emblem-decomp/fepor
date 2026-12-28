#ifndef GAME_MU_THROW_WORK_H
#define GAME_MU_THROW_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef struct MuThrowWork {
  Unit802BB9C4 *UNIT;
  f32 X0;
  f32 Y0;
  f32 H0;
  f32 X1;
  f32 Y1;
  f32 H1;
  u8 PAD4C[0x4];
  s32 CUR;
  s32 MAX;
} MuThrowWork;

PROC_VIEW(MuThrowProc, MuThrowWork)
#endif
