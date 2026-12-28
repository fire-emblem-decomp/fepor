#ifndef GAME_FACE_SLOT_OWNER_WORK_H
#define GAME_FACE_SLOT_OWNER_WORK_H

#include "game/system/proc_view.h"

typedef struct FaceSlotOwnerWork {
  u8 PAD30[0x24];
  Proc802B0BB8 *FACE;
} FaceSlotOwnerWork;

PROC_VIEW(FaceSlotOwnerProc, FaceSlotOwnerWork)

#endif
