#ifndef GAME_MISS_ICON_WORK_H
#define GAME_MISS_ICON_WORK_H

#include "game/system/proc_view.h"

// the word "miss" over a unit

typedef struct OnBtIconRightWork {
  void *TARGET;
  struct ResFixHdr *TEXTURE;
  f32 OFFSET;
  s32 TIMER;
  s32 ALPHA;
} OnBtIconRightWork;

PROC_VIEW(OnBtIconRightProc, OnBtIconRightWork)
#endif
