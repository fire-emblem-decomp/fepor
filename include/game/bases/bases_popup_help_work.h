#ifndef GAME_BASES_POPUP_HELP_WORK_H
#define GAME_BASES_POPUP_HELP_WORK_H

#include "game/system/proc_view.h"

typedef struct BasesPopupHelpWork {
  f32 X;
  f32 Y;
  u8 PAD[0x1C];
  char *MESSAGE;
} BasesPopupHelpWork;

PROC_VIEW(BasesPopupHelpProc, BasesPopupHelpWork)

#endif
