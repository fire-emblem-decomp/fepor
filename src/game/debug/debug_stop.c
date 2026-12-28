#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"

extern u8 lbl_80274740[];

// stops the game with the place in the source and what went wrong
s32 DebugStop(void *FILE_NAME, void *LINE, void *MESSAGE) {
  DebugStopWithTrace(FILE_NAME, LINE, lbl_80274740, MESSAGE);
  return 0;
}
