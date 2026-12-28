#ifndef GAME_FALL_SEQUENCE_WORK_H
#define GAME_FALL_SEQUENCE_WORK_H

#include "game/system/proc_view.h"

typedef struct FallSequenceWork {
  f32 X;
  f32 Y;
} FallSequenceWork;

PROC_VIEW(FallSequenceProc, FallSequenceWork)

#endif
