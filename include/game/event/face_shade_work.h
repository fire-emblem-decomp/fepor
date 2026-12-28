#ifndef GAME_FACE_SHADE_WORK_H
#define GAME_FACE_SHADE_WORK_H

#include "game/system/proc_view.h"

typedef struct FaceShadeWork {
  s32 SLOT;
  s32 FRAME;
  s32 DURATION;
  s32 FROM;
  s32 TO;
  s32 MODE;
} FaceShadeWork;

PROC_VIEW(FaceShadeProc, FaceShadeWork)

#endif
