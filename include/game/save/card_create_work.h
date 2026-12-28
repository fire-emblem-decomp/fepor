#ifndef GAME_CARD_CREATE_WORK_H
#define GAME_CARD_CREATE_WORK_H

#include "game/system/proc_view.h"

struct CardMgr;

// makes the file of the game on a card (E_CreateSeq)
typedef struct CardCreateWork {
  u8 PAD[0x24];
#ifdef __MWERKS__
  s32 BUFFER;
#else
  // the buffer is taken out of the manager when the script begins with it
  struct CardMgr *MANAGER;
#endif
} CardCreateWork;

PROC_VIEW(CardCreateProc, CardCreateWork)

#endif
