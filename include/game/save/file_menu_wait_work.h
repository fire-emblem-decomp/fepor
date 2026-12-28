// the process "E_FileMenuWait", which holds the file menu for some ticks (file_menu.c)
#ifndef GAME_FILE_MENU_WAIT_WORK_H
#define GAME_FILE_MENU_WAIT_WORK_H

#include "game/system/proc_view.h"

typedef struct FileMenuWaitWork {
  f32 ELAPSED;
  f32 DURATION;
} FileMenuWaitWork;

PROC_VIEW(FileMenuWaitProc, FileMenuWaitWork)

#endif
