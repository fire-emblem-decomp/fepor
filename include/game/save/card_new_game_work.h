#ifndef GAME_CARD_NEW_GAME_WORK_H
#define GAME_CARD_NEW_GAME_WORK_H

#include "game/system/proc_view.h"

// makes the save of a new game (CARD_NEW_GAME_SCRIPT)
typedef struct CardNewGameWork {
  u8 PAD[0x30];
  s32 FILE_ID;
  s32 DIFFICULTY;
  s32 FIXED_GROWTH;
} CardNewGameWork;

PROC_VIEW(CardNewGameProc, CardNewGameWork)

#endif
