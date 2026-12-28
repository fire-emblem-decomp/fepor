#ifndef GAME_BUILD_COLOR_WORK_H
#define GAME_BUILD_COLOR_WORK_H

#include "game/system/proc_view.h"

#include "game/gxcolor.h"

typedef struct ColorFadeWork {
  u8 *TARGET;
  s32 ELAPSED;
  s32 DURATION;
  GXColor FROM;
  GXColor TO;
} ColorFadeWork;

PROC_VIEW(ColorFadeProc, ColorFadeWork)
PORT_LAYOUT(ColorFadeWorkLayout,
  PORT_OFFSET(ColorFadeProc, W.TARGET) == 0x30 &&
  PORT_OFFSET(ColorFadeProc, W.ELAPSED) == 0x34 &&
  PORT_OFFSET(ColorFadeProc, W.DURATION) == 0x38 &&
  PORT_OFFSET(ColorFadeProc, W.FROM.r) == 0x3c &&
  PORT_OFFSET(ColorFadeProc, W.FROM.g) == 0x3d &&
  PORT_OFFSET(ColorFadeProc, W.FROM.b) == 0x3e &&
  PORT_OFFSET(ColorFadeProc, W.FROM.a) == 0x3f &&
  PORT_OFFSET(ColorFadeProc, W.TO.r) == 0x40 &&
  PORT_OFFSET(ColorFadeProc, W.TO.g) == 0x41 &&
  PORT_OFFSET(ColorFadeProc, W.TO.b) == 0x42 &&
  PORT_OFFSET(ColorFadeProc, W.TO.a) == 0x43)

#endif
