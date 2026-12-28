#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions_apart.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call get
u8 vm_get(void *NAME) {
  return (s32)EventFlagGet(&lbl_8033A708.EVENT_FLAGS, NAME);
}
