#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

// moves the picture that waits for a button. a number below 0 keeps the old one
void TalkWindowMovePrompt(TalkWindowProc *WINDOW, s16 X, s16 Y) {
  if (X >= 0) WINDOW->W.RECT_X = X;
  if (Y >= 0) WINDOW->W.RECT_Y = Y;
}
