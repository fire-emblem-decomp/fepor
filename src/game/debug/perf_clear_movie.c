#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"

// a movie closed, it takes no time any more
void PerfClearMovie(void) {
  FRAME_TIMES.MOVIE = 0;
}
