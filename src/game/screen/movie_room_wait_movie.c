#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/proto/proc.h"
#include "game/proto/movie.h"

// waits for the end of the movie, start ends it at once
void MovieRoomWaitMovie(Proc802B0BB8 *PROC) {
  s32 TRIG;
  s32 HELD;

  HELD = PLAYER_PAD->held;
  TRIG = HELD & (PLAYER_PAD->prev ^ HELD);
  if (MovieIsPlaying() == 0 || (TRIG & PAD_KEY_START)) {
    ProcWake(PROC);
  }
}
