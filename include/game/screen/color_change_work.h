// E_ColorChange, which takes an actor from one colour to another
#ifndef GAME_COLOR_CHANGE_WORK_H
#define GAME_COLOR_CHANGE_WORK_H

#include "game/system/proc_view.h"
#include "game/gxcolor.h"

struct GNode;

typedef struct ColorChangeWork {
  struct GNode *MODEL;
  u8 PAD34[4];
  s32 DURATION;
  // ticks until it begins
  s32 DELAY;
  s32 ELAPSED;
  GXColor FROM;
  GXColor TO;
} ColorChangeWork;

PROC_VIEW(ColorChangeProc, ColorChangeWork)
PORT_LAYOUT(ColorChangeWorkLayout,
  PORT_OFFSET(ColorChangeProc, W.MODEL) == 0x30 &&
  PORT_OFFSET(ColorChangeProc, W.DURATION) == 0x38 &&
  PORT_OFFSET(ColorChangeProc, W.DELAY) == 0x3c &&
  PORT_OFFSET(ColorChangeProc, W.ELAPSED) == 0x40 &&
  PORT_OFFSET(ColorChangeProc, W.FROM) == 0x44 &&
  PORT_OFFSET(ColorChangeProc, W.TO) == 0x48)

#endif
