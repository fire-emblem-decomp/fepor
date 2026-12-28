#ifndef GAME_FRAME_WAIT_ANY_KEY_WORK_H
#define GAME_FRAME_WAIT_ANY_KEY_WORK_H

#include "game/system/proc_view.h"

typedef struct FrameWaitAnyKeyWork {
  s16 ELAPSED;
  s16 LIMIT;
} FrameWaitAnyKeyWork;

PROC_VIEW(FrameWaitAnyKeyProc, FrameWaitAnyKeyWork)
PORT_LAYOUT(FrameWaitAnyKeyWorkLayout,
  PORT_OFFSET(FrameWaitAnyKeyProc, W.ELAPSED) == 0x30 &&
  PORT_OFFSET(FrameWaitAnyKeyProc, W.LIMIT) == 0x32)

#endif
