#ifndef GAME_MU_RESCUE_WORK_H
#define GAME_MU_RESCUE_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef struct MuRescueWork {
  Unit802BB9C4 *CARRIER;
  Unit802BB9C4 *UNIT;
  f32 X0;
  f32 Y0;
  u8 PAD40[0x4];
  f32 TIME;
} MuRescueWork;

PROC_VIEW(MuRescueProc, MuRescueWork)
#endif
