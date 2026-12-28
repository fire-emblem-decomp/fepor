#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/event/event_search_key.h"

// script call EventGetY
s16 vm_EventGetY(void) {
  return lbl_80329FC0.Y;
}
