#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/event/bri_fader_script.h"
#include "game/event/bri_fader_work.h"
#include "game/proto/proc.h"

// makes a face darker or brighter, in 4 ticks
void FaceSetBrightness(FaceProc *FACE, u8 BRIGHTNESS) {
  u8 FROM = FACE->W.BRIGHTNESS;
  if (FROM != BRIGHTNESS) {
    PortraitBrightnessProc *CHANGE = PROC_VIEW_OF(PortraitBrightnessProc, ProcStart(BRI_FADER_SCRIPT, PROC_OF(FACE)));
    CHANGE->W.PORTRAIT = FACE;
    CHANGE->W.FRAME = 0;
    CHANGE->W.DURATION = 4;
    CHANGE->W.FROM = FROM;
    CHANGE->W.TO = BRIGHTNESS;
  }
}
