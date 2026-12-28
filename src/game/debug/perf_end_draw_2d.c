#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/Prim2D.h"
#include "game/debug/frame_times.h"

#ifdef PORT_GAME_SDK
s32 OSGetTick(void);
#endif

// the end of the 2d layer, with the numbers of its queue
void PerfEndDraw2D(void) {
  Perf8031C7C0 *TIMES;

  TIMES = &FRAME_TIMES;
  TIMES->DRAW_2D = OSGetTick() - TIMES->DRAW_2D;
  Gfx2DGetCounts((s32 *)&FRAME_TIMES.QUEUE_TIME, &FRAME_TIMES.PRIMITIVES, &FRAME_TIMES.STATES, &FRAME_TIMES.QUEUE_BYTES);
}
