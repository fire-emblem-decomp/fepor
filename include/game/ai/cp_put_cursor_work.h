#ifndef GAME_CP_PUT_CURSOR_WORK_H
#define GAME_CP_PUT_CURSOR_WORK_H

#include "game/system/proc_view.h"

typedef struct CpPutCursorWork {
  f32 X;
  f32 Y;
  u8 PAD38[0x28];
  s32 F60;
  s32 TICK;
} CpPutCursorWork;

PROC_VIEW(CpPutCursorProc, CpPutCursorWork)
#endif
