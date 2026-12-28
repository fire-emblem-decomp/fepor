#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void TalkWindowSetLineHeight(TalkWindowProc *WINDOW, s8 HEIGHT) {
  WINDOW->W.LINE_HEIGHT = HEIGHT;
}
