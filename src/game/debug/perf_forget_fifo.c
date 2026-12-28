#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"

// notes that the fifo pointers are no longer those of this frame
void PerfForgetFifo(void) {
  FRAME_TIMES.c4 = 1;
}
