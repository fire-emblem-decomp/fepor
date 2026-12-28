#ifndef GAME_FACE_EYES_WORK_H
#define GAME_FACE_EYES_WORK_H

#include "game/system/proc_view.h"
#include "game/event/face_work.h"

typedef struct FaceEyesWork {
  FaceProc *FACE;
  s16 FREQUENCY;
  s16 SEQUENCE;
  s16 FRAME;
  s32 TIMER;
} FaceEyesWork;

PROC_VIEW(FaceEyesProc, FaceEyesWork)

#endif
