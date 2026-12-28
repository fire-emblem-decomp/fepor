#ifndef GAME_NO_DAMAGE_ICON_WORK_H
#define GAME_NO_DAMAGE_ICON_WORK_H

#include "game/system/proc_view.h"

// the words "no damage" over a unit

typedef struct OnBtIconLeftWork {
  void *TARGET;
  struct ResFixHdr *TEXTURE;
  f32 OFFSET;
  s32 TIMER;
  s32 ALPHA;
} OnBtIconLeftWork;

PROC_VIEW(OnBtIconLeftProc, OnBtIconLeftWork)
#endif
