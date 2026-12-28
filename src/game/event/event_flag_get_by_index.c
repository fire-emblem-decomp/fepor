#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

u8 EventFlagGetByIndex(EventFlagTable *FLAGS, s32 INDEX) {
  return event_flag_is_set(FLAGS, INDEX);
}
