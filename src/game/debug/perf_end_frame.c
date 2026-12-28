#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"
#ifdef PORT_GAME_SDK
s32 OSGetTick(void);
#endif

// the time from the start of the frame
void PerfEndFrame(void) {
  FRAME_TIMES.TOTAL = OSGetTick() - FRAME_TIMES.START;
}
