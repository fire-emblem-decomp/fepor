#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif

void PerfStartDraw2D(void) {
  FRAME_TIMES.DRAW_2D = OSGetTick();
}
