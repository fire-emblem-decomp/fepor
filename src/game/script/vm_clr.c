#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call clr
s32 vm_clr(sptr NAME) {
  EventFlagClear(&lbl_8033A708.EVENT_FLAGS, (const char *)NAME);
  return 0;
}
