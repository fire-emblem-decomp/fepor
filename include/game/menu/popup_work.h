#ifndef GAME_POPUP_WORK_H
#define GAME_POPUP_WORK_H

#include "game/system/proc_view.h"

typedef struct PopupWork {
  f32 FROM;
  f32 TO;
  s16 WIDTH;
  s8 PHASE;
  s8 END;
  s8 STEP;
  s8 INDEX;
  char MESSAGE[0x30];
} PopupWork;

PROC_VIEW(PopupProc, PopupWork)
PORT_LAYOUT(PopupWorkLayout,
  PORT_OFFSET(PopupProc, W.FROM) == 0x30 &&
  PORT_OFFSET(PopupProc, W.TO) == 0x34 &&
  PORT_OFFSET(PopupProc, W.WIDTH) == 0x38 &&
  PORT_OFFSET(PopupProc, W.PHASE) == 0x3a &&
  PORT_OFFSET(PopupProc, W.END) == 0x3b &&
  PORT_OFFSET(PopupProc, W.STEP) == 0x3c &&
  PORT_OFFSET(PopupProc, W.INDEX) == 0x3d &&
  PORT_OFFSET(PopupProc, W.MESSAGE) == 0x3e)

#endif
