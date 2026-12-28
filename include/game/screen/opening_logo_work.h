#ifndef GAME_OPENING_LOGO_WORK_H
#define GAME_OPENING_LOGO_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"

// image and blink fields (inferred)

typedef struct OpeningLogoWork {
  ResFixHdr *PALETTE;
  s32 IMAGE;
  u8 BLINK;
  u8 PAD39[0x3];
  u32 BLINK_TICK;
  s32 PREVIOUS_HEAP;
  s32 LOGO_HEAP;
} OpeningLogoWork;

PROC_VIEW(OpeningLogoProc, OpeningLogoWork)
#endif
