#ifndef GAME_FACE_ZOOM_WORK_H
#define GAME_FACE_ZOOM_WORK_H

#include "game/system/proc_view.h"
#include "game/event/face_work.h"

typedef struct FaceZoomWork {
  FaceProc *FACE;
  f32 SCALE;
} FaceZoomWork;

PROC_VIEW(FaceZoomProc, FaceZoomWork)

#endif
