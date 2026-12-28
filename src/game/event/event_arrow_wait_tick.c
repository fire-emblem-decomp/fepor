#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/system/game_flags.h"
#include "game/proto/proc.h"
#include "game/proto/event_arrows.h"

// waits for the arrows, not while the player skips the event
void EventArrowWaitTick(Proc802B0BB8 *PROC) {
  if (lbl_803753B0 & 1) {
    ProcWake(PROC);
    return;
  }
  if (EventArrowsAreGrowing() == 0) {
    ProcWake(PROC);
  }
}
