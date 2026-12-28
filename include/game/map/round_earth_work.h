#ifndef GAME_ROUND_EARTH_WORK_H
#define GAME_ROUND_EARTH_WORK_H

#include "game/system/proc_view.h"

typedef struct RoundBattleWork {
  u8 PAD[0x30];
  s32 TARGET_INDEX;
} RoundBattleWork;

PROC_VIEW(RoundBattleProc, RoundBattleWork)

#endif
