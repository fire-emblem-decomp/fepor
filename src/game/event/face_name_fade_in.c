#include "m2c/m2c_prelude.h"
#include "game/event/face_name_work.h"

// the name fades in
void FaceNameFadeIn(DialogLabelProc *LABEL) {
  LABEL->W.FADE_FROM = 0;
  LABEL->W.FADE_TO = 0xFF;
  LABEL->W.FADE_FRAME = 0;
  LABEL->W.FADE_DURATION = 8U;
  PROC_OF(LABEL)->TIMER = (s16)LABEL->W.FADE_DURATION;
}
