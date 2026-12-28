// the process E_TI, the menu of a lesson. NAME is the lesson (its script function), which starts again when the player wants
// that, FLAGS is lbl_803753B0 as it was before
#ifndef GAME_LESSON_MENU_WORK_H
#define GAME_LESSON_MENU_WORK_H
#include "game/system/proc_view.h"
typedef struct ProcSelWork {
  char NAME[0x20];
  u8 pad20[0x3C - 0x20];
  s32 FLAGS;
} ProcSelWork;
PROC_VIEW(ProcSel, ProcSelWork)
#endif
