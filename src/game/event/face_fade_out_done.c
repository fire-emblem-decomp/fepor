#include "m2c/m2c_prelude.h"
#include "game/event/face_work.h"
#include "game/event/face_fader_work.h"
#include "game/proto/proc.h"
#include "game/proto/event_functions.h"
#include "game/event/face_slots.h"

// the end of the fade that FaceFadeOutAndEnd starts: the face goes, and its slot is free
void FaceFadeOutDone(u8 *FADE) {
  u8 *FACE;
  void **SLOT;

  FACE = (u8 *)((SpriteFadeProc *)FADE)->W.SPRITE;
  if (FACE != NULL) {
    SLOT = &lbl_8031C700[((FaceProc *)FACE)->W.SLOT];
    if (*SLOT != NULL) {
      ProcEnd(*SLOT);
    }
    *SLOT = NULL;
  }
}
