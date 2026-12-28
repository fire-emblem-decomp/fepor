#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif

void PerfEndDraw3D(void) {
  FRAME_TIMES.DRAW_3D = OSGetTick() - FRAME_TIMES.DRAW_3D;
}
