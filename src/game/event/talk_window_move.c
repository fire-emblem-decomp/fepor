#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void TalkWindowMove(TalkWindowProc *WINDOW, s16 X, s16 Y) {
  WINDOW->W.X = X;
  WINDOW->W.Y = Y;
}
