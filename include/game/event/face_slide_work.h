#ifndef GAME_FACE_SLIDE_WORK_H
#define GAME_FACE_SLIDE_WORK_H

#include "game/system/proc_view.h"

typedef struct FaceSlideWork {
  f32 FROM_X;
  f32 TO_X;
  s32 DURATION;
  s32 FRAME;
  Proc802B0BB8 *FACE;
} FaceSlideWork;

PROC_VIEW(FaceSlideProc, FaceSlideWork)

#endif
