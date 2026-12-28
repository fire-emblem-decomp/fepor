#ifndef GAME_FACE_FADER_WORK_H
#define GAME_FACE_FADER_WORK_H

#include "game/system/proc_view.h"

typedef struct SpriteFadeWork {
  // the face whose alpha fades
  struct FaceProc *SPRITE;
  s32 FRAME;
  s32 DURATION;
  s32 FROM_ALPHA;
  s32 TO_ALPHA;
} SpriteFadeWork;

PROC_VIEW(SpriteFadeProc, SpriteFadeWork)

#endif
