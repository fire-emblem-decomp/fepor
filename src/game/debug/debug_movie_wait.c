#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/movie.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"

#ifdef __MWERKS__
u8 MovieIsPlaying();
#endif

// waits for the end of a movie, or for start, which closes it
void DebugMovieWait(Proc802B0BB8 *PROC) {
  s32 HELD;

  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_START) {
    MovieStop();
    ProcWake(PROC);
    return;
  }
  if (MovieIsPlaying() == 0) {
    ProcWake(PROC);
  }
}
