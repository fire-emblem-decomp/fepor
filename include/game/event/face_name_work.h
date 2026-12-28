// the name of the speaker over the face, E_FaceName
#ifndef GAME_FACE_NAME_WORK_H
#define GAME_FACE_NAME_WORK_H

#include "game/system/proc_view.h"

typedef struct DialogLabelWork {
  char NAME[0x14];
  // whose name it is, the key of the face
  void *KEY;
  s16 X;
  s16 Y;
  u8 FADE_FROM;
  u8 FADE_TO;
  u8 FADE_FRAME;
  u8 FADE_DURATION;
  u8 ALPHA;
  u8 TEXT_WIDTH;
} DialogLabelWork;

PROC_VIEW(DialogLabelProc, DialogLabelWork)

#endif
