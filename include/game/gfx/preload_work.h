#ifndef GAME_PRELOAD_WORK_H
#define GAME_PRELOAD_WORK_H

#include "game/system/proc_view.h"

typedef struct PreloadWork {
  char PATH[0x38];
  u16 TICKS;
  u8 PAD6A[0x2];
  void (*ON_READY)(void *);
} PreloadWork;

PROC_VIEW(PreloadProc, PreloadWork)
PORT_LAYOUT(PreloadWorkLayout,
  PORT_OFFSET(PreloadProc, W.PATH) == 0x30 &&
  PORT_OFFSET(PreloadProc, W.TICKS) == 0x68 &&
  PORT_OFFSET(PreloadProc, W.ON_READY) == 0x6c)

#endif
