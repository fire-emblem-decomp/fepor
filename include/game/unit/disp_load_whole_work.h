#ifndef GAME_DISP_LOAD_WHOLE_WORK_H
#define GAME_DISP_LOAD_WHOLE_WORK_H

#include "game/system/proc_view.h"

typedef struct DispLoadWholeWork {
  u8 PAD[0x30];
  s32 ELAPSED;
} DispLoadWholeWork;

PROC_VIEW(DispLoadWholeProc, DispLoadWholeWork)

#endif
