#ifndef GAME_STEAL_SEQUENCE_WORK_H
#define GAME_STEAL_SEQUENCE_WORK_H

#include "game/system/proc_view.h"
#include "game/item/item_slot.h"

typedef struct StealSequenceWork {
  u8 PAD30[0x24];
  ItemSlot *SLOT;
} StealSequenceWork;

PROC_VIEW(StealSequenceProc, StealSequenceWork)

#endif
