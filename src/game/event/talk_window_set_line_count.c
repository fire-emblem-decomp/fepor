#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void TalkWindowSetLineCount(TalkWindowProc *WINDOW, s8 COUNT) {
  WINDOW->W.LINE_COUNT = COUNT;
}
