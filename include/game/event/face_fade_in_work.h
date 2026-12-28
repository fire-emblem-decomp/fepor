#ifndef GAME_FACE_FADE_IN_WORK_H
#define GAME_FACE_FADE_IN_WORK_H

#include "game/system/proc_view.h"

typedef struct FaceFadeInWork {
  u8 PAD30[0x30];
  s32 SLOT;
  s32 DURATION;
  s32 FRAME;
} FaceFadeInWork;

PROC_VIEW(FaceFadeInProc, FaceFadeInWork)

#endif
