#ifndef GAME_MENU_HOLDER_WORK_H
#define GAME_MENU_HOLDER_WORK_H

#include "game/system/proc_view.h"

typedef struct MenuHolderWork {
  s32 TICKS;
} MenuHolderWork;

PROC_VIEW(MenuHolderProc, MenuHolderWork)
PORT_LAYOUT(MenuHolderWorkLayout, PORT_OFFSET(MenuHolderProc, W.TICKS) == 0x30)

#endif
