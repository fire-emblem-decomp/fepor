#ifndef GAME_FLASH_WORK_H
#define GAME_FLASH_WORK_H

#include "game/system/proc_view.h"
#include "game/gxcolor.h"

typedef struct ColorFadeWork802939B8 {
  u8 PAD[2];
  u16 STATE;
  GXColor COLOR;
  u16 IN_ELAPSED;
  u16 IN_DURATION;
  u16 OUT_ELAPSED;
  u16 OUT_DURATION;
} ColorFadeWork802939B8;

PROC_VIEW(ColorFadeProc802939B8, ColorFadeWork802939B8)

#endif
