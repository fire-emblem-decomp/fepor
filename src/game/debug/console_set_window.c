#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/console_record.h"

// moves the debug console and sets its size and the height of its lines. a number below 0 leaves things as they are
void ConsoleSetWindow(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 LINE_HEIGHT) {
  s16 LEFT;

  if (X >= 0) {
    lbl_803753A0->X = X;
  }
  if (Y >= 0) {
    lbl_803753A0->Y = Y;
  }
  if (WIDTH >= 0) {
    lbl_803753A0->WIDTH = WIDTH;
  }
  if (HEIGHT >= 0) {
    lbl_803753A0->HEIGHT = HEIGHT;
  }
  if (LINE_HEIGHT >= 0) {
    lbl_803753A0->LINE_HEIGHT = LINE_HEIGHT;
  }
  LEFT = lbl_803753A0->X;
  if ((s32)(LEFT + lbl_803753A0->WIDTH) > 640) {
    lbl_803753A0->WIDTH = (s16)(639 - LEFT);
  }
  lbl_803753A0->LINES_SHOWN = (s16)(HEIGHT / LINE_HEIGHT);
}
