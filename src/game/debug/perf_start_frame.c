#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/debug/gpu_counts.h"
#include "game/debug/frame_times.h"

void GXClearGPMetric(void);
#ifdef PORT_GAME_SDK
void GXGetFifoPtrs(void *fifo, void **readPtr, void **writePtr);
u32 OSGetTick(void);
#endif

// a frame starts
void PerfStartFrame(void) {
  void *READ;

  FRAME_TIMES.START = OSGetTick();
  GXClearGPMetric();
  GXGetFifoPtrs(DemoGetFifo(), &READ, &GPU_COUNTS.FIFO_START);
}
