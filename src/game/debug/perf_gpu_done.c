#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/debug/gpu_counts.h"
#include "game/debug/frame_times.h"

#ifdef PORT_GAME_SDK
void GXClearPixMetric(void);
void GXGetFifoPtrs(void *fifo, void **read_ptr, void **write_ptr);
#endif
void GXReadGPMetric(u32 *cnt0, u32 *cnt1);
#ifdef PORT_GAME_SDK
void GXReadPixMetric(u32 *a, u32 *b, u32 *c, u32 *d, u32 *e, u32 *f);
#endif
void GXSetGPMetric(s32 perf0, s32 perf1);
#ifdef PORT_GAME_SDK
s32 OSGetTick(void);
#endif

extern s32 lbl_80293F78[];
extern s32 lbl_80293FAC[];

// the gpu is done with the frame: reads its counters, and picks the next pair to count
void PerfGpuDone(void) {
  void *READ;

  FRAME_TIMES.GPU_DONE = OSGetTick() - FRAME_TIMES.START;
  GXReadGPMetric(&GPU_COUNTS.COUNTS0[GPU_COUNTS.INDEX0], &GPU_COUNTS.COUNTS1[GPU_COUNTS.INDEX1]);
  GPU_COUNTS.INDEX0++;
  if (lbl_80293F78[GPU_COUNTS.INDEX0] < 0) {
    GPU_COUNTS.INDEX0 = 0;
  }
  GPU_COUNTS.INDEX1++;
  if (lbl_80293FAC[GPU_COUNTS.INDEX1] < 0) {
    GPU_COUNTS.INDEX1 = 0;
  }
  GXSetGPMetric(lbl_80293F78[GPU_COUNTS.INDEX0], lbl_80293FAC[GPU_COUNTS.INDEX1]);
  GXReadPixMetric(&GPU_COUNTS.PIXELS[0], &GPU_COUNTS.PIXELS[1], &GPU_COUNTS.PIXELS[2], &GPU_COUNTS.PIXELS[3], &GPU_COUNTS.PIXELS[4], &GPU_COUNTS.PIXELS[5]);
  GXGetFifoPtrs(DemoGetFifo(), &READ, &GPU_COUNTS.FIFO_END);
  GXClearPixMetric();
}
