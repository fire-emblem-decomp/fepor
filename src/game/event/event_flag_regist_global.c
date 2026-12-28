#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/ident_base.h"

// adds a flag that all chapters share, not set yet
void EventFlagRegistGlobal(EventFlagTable *FLAGS, char *NAME) {
  s32 i;
  for (i = 0; i < EVENT_FLAG_COUNT; i++) {
    if (FLAGS->NAMES[i] == NULL) {
      FLAGS->NAMES[i] = NAME;
      FLAGS->HASHES[i] = IdentHash(NAME);
      event_flag_clear(FLAGS, i);
      return;
    }
  }
}
