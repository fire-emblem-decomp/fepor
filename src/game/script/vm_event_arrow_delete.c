#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_arrows.h"

// script call EventArrowDelete
s32 vm_EventArrowDelete(void) {
  EventArrowsEnd();
  return 1;
}
