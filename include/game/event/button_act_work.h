#ifndef GAME_BUTTON_ACT_WORK_H
#define GAME_BUTTON_ACT_WORK_H

#include "game/system/proc_view.h"

struct T_80109490;

typedef struct ButtonActWork {
  struct T_80109490 *RECT;
} ButtonActWork;

PROC_VIEW(ButtonActProc, ButtonActWork)
#endif
