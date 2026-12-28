#ifndef GAME_CARD_ERASE_WORK_H
#define GAME_CARD_ERASE_WORK_H

#include "game/system/proc_view.h"

// erases a file of the menu (CARD_ERASE_SCRIPT)
typedef struct CardEraseWork {
  u8 PAD[0x30];
  s32 FILE_ID;
} CardEraseWork;

PROC_VIEW(CardEraseProc, CardEraseWork)

#endif
