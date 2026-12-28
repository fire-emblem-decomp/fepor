#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void TalkWindowSetWidth(TalkWindowProc *WINDOW, s16 WIDTH) {
  WINDOW->W.WIDTH = WIDTH;
}
