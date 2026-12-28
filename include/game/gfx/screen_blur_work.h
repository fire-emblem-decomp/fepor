#ifndef GAME_SCREEN_BLUR_WORK_H
#define GAME_SCREEN_BLUR_WORK_H

#include "game/system/proc_view.h"

typedef struct ScreenBlurWork {
  u8 *BUFFER;
  u8 ALPHA;
  s8 TICKS;
  s8 DIRECTION;
  u8 SKIP;
} ScreenBlurWork;

PROC_VIEW(ScreenBlurProc, ScreenBlurWork)
PORT_LAYOUT(ScreenBlurWorkLayout,
  PORT_OFFSET(ScreenBlurProc, W.BUFFER) == 0x30 &&
  PORT_OFFSET(ScreenBlurProc, W.ALPHA) == 0x34 &&
  PORT_OFFSET(ScreenBlurProc, W.TICKS) == 0x35 &&
  PORT_OFFSET(ScreenBlurProc, W.DIRECTION) == 0x36 &&
  PORT_OFFSET(ScreenBlurProc, W.SKIP) == 0x37)

#endif
