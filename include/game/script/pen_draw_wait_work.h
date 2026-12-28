#ifndef GAME_PEN_DRAW_WAIT_WORK_H
#define GAME_PEN_DRAW_WAIT_WORK_H

#include "game/system/proc_view.h"
#include "game/event/gmap_record.h"

typedef struct PenDrawWaitWork {
  u8 PAD[0x24];
  GMap *SLOT;
} PenDrawWaitWork;

PROC_VIEW(PenDrawWaitProc, PenDrawWaitWork)

#endif
