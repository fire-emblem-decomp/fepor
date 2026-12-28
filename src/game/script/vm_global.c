#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call global: adds a flag that all chapters share
s32 vm_global(sptr NAME) {
  EventFlagRegistGlobal(&lbl_8033A708.EVENT_FLAGS, (char *)NAME);
  return 1;
}
