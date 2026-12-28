#ifndef GAME_MU_DROP_OFF_WORK_H
#define GAME_MU_DROP_OFF_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef struct MuDropOffWork {
  Unit802BB9C4 *CARRIER;
  Unit802BB9C4 *UNIT;
  f32 X0;
  f32 Y0;
  u8 PAD40[0x4];
  s32 X1;
  s32 Y1;
  f32 TIME;
} MuDropOffWork;

PROC_VIEW(MuDropOffProc, MuDropOffWork)
#endif
