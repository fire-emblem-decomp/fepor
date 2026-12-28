#ifndef GAME_RECT_MOVE_WORK_H
#define GAME_RECT_MOVE_WORK_H

#include "game/system/proc_view.h"

typedef struct RectMoveWork {
  f32 FROM_SCALE_Y;
  f32 TO_SCALE_Y;
  u8 PAD38[4];
  f32 FROM_X;
  f32 FROM_Y;
  f32 FROM_SCALE_X;
  f32 TO_X;
  f32 TO_Y;
  f32 TO_SCALE_X;
  char *RECT_KEY;
  u8 PAD58[8];
  s32 FRAME;
  s32 DURATION;
  s32 F68; // (inferred)
} RectMoveWork;

PROC_VIEW(RectMoveProc, RectMoveWork)

#endif
