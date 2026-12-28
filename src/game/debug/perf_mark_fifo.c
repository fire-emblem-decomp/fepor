#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/debug/frame_times.h"

#ifdef PORT_GAME_SDK
void GXGetFifoPtrs(void *fifo, void **readPtr, void **writePtr);
#endif

// notes how far the fifo is once everything is drawn
void PerfMarkFifo(void) {
  void *READ;

  FRAME_TIMES.c4 = 0;
  GXGetFifoPtrs(DemoGetFifo(), &READ, &FRAME_TIMES.FIFO_WRITE);
}
