// the process "E_FileMenuMessWin", a message over the file menu that waits for a button (file_menu.c)
#ifndef GAME_FILE_MENU_MESSAGE_WORK_H
#define GAME_FILE_MENU_MESSAGE_WORK_H

#include "game/save/file_menu_work.h"

typedef struct FileMenuMessageWork {
  FileMenuState *MENU;
  char *MESSAGE_KEY;
  // the sound of the first answer
  char *SOUND_KEY;
  // with yes and no
  u8 ASKS;
  // which of the two cursors of the menu goes to the answers
  s32 CURSOR;
  u8 WARNS;
} FileMenuMessageWork;

PROC_VIEW(FileMenuMessageProc, FileMenuMessageWork)

#endif
