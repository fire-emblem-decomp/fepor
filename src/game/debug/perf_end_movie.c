#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif

// how long the movie took to decode, between PerfStartMovie and here
void PerfEndMovie(void) {
  FRAME_TIMES.MOVIE = OSGetTick() - FRAME_TIMES.MOVIE;
}
