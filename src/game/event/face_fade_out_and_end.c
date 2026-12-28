#include "m2c/m2c_prelude.h"
#include "game/event/face_fader_work.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/event/face_fader_script.h"

// a face of a conversation fades out within eight ticks and is gone then
void FaceFadeOutAndEnd(void *FACE, void *PARENT) {
  SpriteFadeProc *FADE = PROC_VIEW_OF(SpriteFadeProc, ProcStartUnder(lbl_80292CEC, (uptr)PARENT));
  FADE->W.SPRITE = (struct FaceProc *)FACE;
  FADE->W.FRAME = 0;
  FADE->W.DURATION = 8;
  (PROC_OF(FADE))->TIMER = 8;
  FADE->W.FROM_ALPHA = 0xFF;
  FADE->W.TO_ALPHA = 0;
  ProcSetOnEnd(PROC_OF(FADE), (void (*)(Proc802B0BB8 *))FaceFadeOutDone);
}
