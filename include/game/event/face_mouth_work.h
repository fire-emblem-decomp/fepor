#ifndef GAME_FACE_MOUTH_WORK_H
#define GAME_FACE_MOUTH_WORK_H

#include "game/system/proc_view.h"
#include "game/event/face_work.h"

typedef struct FaceMouthWork {
  FaceProc *FACE;
  s16 FRAME;
  s16 TIMER;
} FaceMouthWork;

PROC_VIEW(FaceMouthProc, FaceMouthWork)

#endif
