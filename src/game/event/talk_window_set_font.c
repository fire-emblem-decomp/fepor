#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void TalkWindowSetFont(TalkWindowProc *WINDOW, s8 SIZE, s8 FONT) {
  WINDOW->W.SIZE = SIZE;
  WINDOW->W.FONT = FONT;
}
