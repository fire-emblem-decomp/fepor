#ifndef GAME_MAP_VIEW_WORK_H
#define GAME_MAP_VIEW_WORK_H

#include "game/system/proc_view.h"

typedef struct BattleVisualizeWork {
  void *VISUALS;
  u8 PAD34[0x2C];
  s32 HOLD_COUNT;
} BattleVisualizeWork;

PROC_VIEW(BattleVisualizeProc, BattleVisualizeWork)

#endif
