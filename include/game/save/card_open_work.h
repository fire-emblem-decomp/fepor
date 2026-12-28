#ifndef GAME_CARD_OPEN_WORK_H
#define GAME_CARD_OPEN_WORK_H

#include "game/system/proc_view.h"

// reads the file of the game from the card (E_OpenSeq)
typedef struct CardOpenWork {
  u8 PAD[0x24];
  void *BUFFER;
  u8 PAD58[8];
  // the card has to be the one the game was started with
  s32 SAME_CARD;
} CardOpenWork;

PROC_VIEW(CardOpenProc, CardOpenWork)

#endif
