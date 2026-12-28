#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions_apart.h"
#include "game/event/event_flag_index.h"

#pragma use_lmw_stmw on

// whether a script flag is set. an event without a flag has an empty name, so it is never over
u8 EventFlagGet(EventFlagTable *FLAGS, char *NAME) {
  s32 INDEX;

  if (*NAME == 0) {
    return 0;
  }
  INDEX = event_flag_index(FLAGS, NAME);
  if (INDEX < 0) {
    return 0;
  }
  return event_flag_is_set(FLAGS, INDEX);
}
