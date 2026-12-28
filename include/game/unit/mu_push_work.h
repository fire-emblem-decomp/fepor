#ifndef GAME_MU_PUSH_WORK_H
#define GAME_MU_PUSH_WORK_H

#include "game/system/proc_view.h"

typedef struct MuPushWork {
  u8 PAD30[0x30];
  s32 TIME;
} MuPushWork;

PROC_VIEW(MuPushProc, MuPushWork)
#endif
