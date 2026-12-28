#ifndef GAME_FACE_FADE_OUT_WORK_H
#define GAME_FACE_FADE_OUT_WORK_H

#include "game/system/proc_view.h"

typedef struct FaceFadeOutWork {
  u8 PAD30[0x30];
  s32 SLOT;
  s32 DURATION;
  s32 FRAME;
  s32 FROM_ALPHA;
} FaceFadeOutWork;

PROC_VIEW(FaceFadeOutProc, FaceFadeOutWork)

#endif
