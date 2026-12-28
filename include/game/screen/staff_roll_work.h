// the process "StaffRollProc", the credits (finale.c)
#ifndef GAME_STAFF_ROLL_WORK_H
#define GAME_STAFF_ROLL_WORK_H

#include "game/system/proc_view.h"

typedef struct StaffRollWork {
  u32 LINES;
  // where the first line is, from the bottom of the screen upwards
  f32 SCROLL;
  f32 DISTANCE;
  // how far it goes in a tick
  f32 STEP;
  s32 TICKS;
} StaffRollWork;

PROC_VIEW(StaffRollProc, StaffRollWork)
PORT_LAYOUT(StaffRollWorkLayout,
  PORT_OFFSET(StaffRollProc, W.LINES) == 0x30 &&
  PORT_OFFSET(StaffRollProc, W.SCROLL) == 0x34 &&
  PORT_OFFSET(StaffRollProc, W.DISTANCE) == 0x38 &&
  PORT_OFFSET(StaffRollProc, W.STEP) == 0x3c &&
  PORT_OFFSET(StaffRollProc, W.TICKS) == 0x40)

#endif
