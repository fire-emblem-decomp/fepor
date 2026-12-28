#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif

void PerfEndAfter2D(void) {
  FRAME_TIMES.AFTER_2D = OSGetTick() - FRAME_TIMES.AFTER_2D;
}
