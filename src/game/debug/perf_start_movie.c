#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif

// the times of a frame come in pairs like this one: the clock when something starts, and in the function before what it took
void PerfStartMovie(void) {
  FRAME_TIMES.MOVIE = OSGetTick();
}
