#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/event/event_flag_index.h"

#pragma use_lmw_stmw on

void EventFlagSet(EventFlagTable *FLAGS, const char *NAME) {
  s32 INDEX = event_flag_index(FLAGS, NAME);
  if (INDEX >= 0) {
    event_flag_set(FLAGS, INDEX);
  }
}
