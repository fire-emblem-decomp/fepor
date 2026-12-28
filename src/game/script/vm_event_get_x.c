#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/event/event_search_key.h"

// script call EventGetX
s16 vm_EventGetX(void) {
  return lbl_80329FC0.X;
}
