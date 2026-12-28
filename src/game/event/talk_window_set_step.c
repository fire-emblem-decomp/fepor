#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void TalkWindowSetStep(TalkWindowProc *WINDOW, s8 STEP) {
  WINDOW->W.STEP = STEP;
}
