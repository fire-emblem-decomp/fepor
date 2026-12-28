// a face that gets darker or brighter, E_BriFader
#ifndef GAME_BRI_FADER_WORK_H
#define GAME_BRI_FADER_WORK_H

#include "game/system/proc_view.h"
#include "game/event/face_work.h"

typedef struct PortraitBrightnessWork {
  FaceProc *PORTRAIT;
  u8 FROM;
  u8 TO;
  u8 FRAME;
  u8 DURATION;
} PortraitBrightnessWork;

PROC_VIEW(PortraitBrightnessProc, PortraitBrightnessWork)

#endif
