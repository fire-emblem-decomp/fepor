#include "m2c/m2c_prelude.h"
#include "game/script/event_arrow_wait_script.h"
#include "game/system/game_flags.h"
#include "game/proto/script_functions.h"
#include "game/proto/proc.h"
#include "game/proto/event_runner.h"
#include "game/proto/event_arrows.h"

// script call EventArrowWait. the script stops until all arrows are where they go to
s32 vm_EventArrowWait(void) {
  if (lbl_803753B0 & 1) {
    return 0;
  }
  if (EventArrowsAreGrowing()) {
    ProcStartBlocking(EventArrowWaitScript, EventGetParent());
    VmYield();
  }
  return 1;
}
