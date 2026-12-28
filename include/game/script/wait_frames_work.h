#ifndef GAME_WAIT_FRAMES_WORK_H
#define GAME_WAIT_FRAMES_WORK_H

#include "game/system/proc_view.h"

typedef struct WaitFramesWork {
  u8 PAD[0x30];
  s32 FRAMES;
} WaitFramesWork;

PROC_VIEW(WaitFramesProc, WaitFramesWork)

#endif
