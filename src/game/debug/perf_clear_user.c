#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/frame_times.h"

// clears what the game counted for itself
void PerfClearUser(void) {
  FRAME_TIMES.USER[0] = 0;
  FRAME_TIMES.USER[1] = 0;
  FRAME_TIMES.USER[2] = 0;
  FRAME_TIMES.USER[3] = 0;
  FRAME_TIMES.USER[4] = 0;
  FRAME_TIMES.USER[5] = 0;
  FRAME_TIMES.USER[6] = 0;
  FRAME_TIMES.USER[7] = 0;
  FRAME_TIMES.USER_COUNT[0] = 0;
  FRAME_TIMES.USER_COUNT[1] = 0;
  FRAME_TIMES.USER_COUNT[2] = 0;
  FRAME_TIMES.USER_COUNT[3] = 0;
}
