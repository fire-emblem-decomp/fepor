#ifndef GAME_CAPTURE_COPY_WORK_H
#define GAME_CAPTURE_COPY_WORK_H

#include "game/system/proc_view.h"

typedef struct CaptureCopyWork {
  u8 PAD[0x24];
  Proc802B0BB8 *SOURCE;
} CaptureCopyWork;

PROC_VIEW(CaptureCopyProc, CaptureCopyWork)

#endif
