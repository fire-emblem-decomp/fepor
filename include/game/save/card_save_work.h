#ifndef GAME_CARD_SAVE_WORK_H
#define GAME_CARD_SAVE_WORK_H

#include "game/system/proc_view.h"
#include "game/save/save_slot.h"

// saves the game after a chapter or in the bases (CARD_SAVE_SCRIPT)
typedef struct CardSaveWork {
  u8 PAD[0x24];
  SaveSlot801E4640 *SAVE;
} CardSaveWork;

PROC_VIEW(CardSaveProc, CardSaveWork)

#endif
