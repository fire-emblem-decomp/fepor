#ifndef GAME_DELAYED_CALL_WORK_H
#define GAME_DELAYED_CALL_WORK_H

#include "game/system/proc_view.h"

typedef struct DelayedCallWork {
  void (*CALL)(void *);
  void *ARG;
  s32 TICKS;
} DelayedCallWork;

PROC_VIEW(DelayedCallProc, DelayedCallWork)
PORT_LAYOUT(DelayedCallWorkLayout,
  PORT_OFFSET(DelayedCallProc, W.CALL) == 0x30 &&
  PORT_OFFSET(DelayedCallProc, W.ARG) == 0x34 &&
  PORT_OFFSET(DelayedCallProc, W.TICKS) == 0x38)

#endif
