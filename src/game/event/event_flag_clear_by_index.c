#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

void EventFlagClearByIndex(EventFlagTable *FLAGS, s32 INDEX) {
  event_flag_clear(FLAGS, INDEX);
}
