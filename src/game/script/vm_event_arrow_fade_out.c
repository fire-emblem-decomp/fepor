#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_arrows.h"

// script call EventArrowFadeOut
s32 vm_EventArrowFadeOut(s32 ARROW) {
  EventArrowFadeOut(EventArrowGet(ARROW));
  return 1;
}
