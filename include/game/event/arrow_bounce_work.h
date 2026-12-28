#ifndef GAME_ARROW_BOUNCE_WORK_H
#define GAME_ARROW_BOUNCE_WORK_H

#include "game/system/proc_view.h"

// moves the picture of an arrow, its parent
typedef struct TutorialArrowWork {
  // where the picture was
  f32 X;
  f32 Y;
  // in milliseconds
  s32 PERIOD;
  // in pixels
  f32 AMPLITUDE;
  f32 DIR_X;
  f32 DIR_Y;
} TutorialArrowWork;

PROC_VIEW(TutorialArrowProc, TutorialArrowWork)
#endif
