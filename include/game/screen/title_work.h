#ifndef GAME_TITLE_WORK_H
#define GAME_TITLE_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"

typedef struct TitleWork {
  ResFixHdr *PALETTE;
  s32 FRAME;
  u8 STARTED;
} TitleWork;

PROC_VIEW(TitleProc, TitleWork)

#endif
