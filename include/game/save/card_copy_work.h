#ifndef GAME_CARD_COPY_WORK_H
#define GAME_CARD_COPY_WORK_H

#include "game/system/proc_view.h"
#include "game/save/save_slot.h"

// copies a file of the menu to another place (CARD_COPY_SCRIPT)
typedef struct CardCopyWork {
  u8 PAD[0x24];
  SaveSlot801E4640 *COPY;
  u8 PAD58[8];
  s32 FROM;
  s32 TO;
} CardCopyWork;

PROC_VIEW(CardCopyProc, CardCopyWork)

#endif
