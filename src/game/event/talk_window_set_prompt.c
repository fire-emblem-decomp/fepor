#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

// the picture that waits for a button
void TalkWindowSetPrompt(TalkWindowProc *WINDOW, s32 KEY, s16 X, s16 Y) {
  WINDOW->W.RECT_KEY = (u32)KEY;
  WINDOW->W.RECT_X = X;
  WINDOW->W.RECT_Y = Y;
}
