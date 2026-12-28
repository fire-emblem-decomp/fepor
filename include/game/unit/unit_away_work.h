#ifndef GAME_UNIT_AWAY_WORK_H
#define GAME_UNIT_AWAY_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"
#include "game/vec3.h"

typedef struct UnitAwayWork {
  Unit802BB9C4 *UNIT;
  s32 CUR;
  s32 DIR1;
  s32 DIR2;
  Vec POS;
  f32 TARGET_X;
  f32 TARGET_Y;
  f32 START_X;
  f32 START_Y;
  f32 DX;
  f32 DY;
  u8 FAST;
} UnitAwayWork;

PROC_VIEW(UnitAwayProc, UnitAwayWork)
#endif
