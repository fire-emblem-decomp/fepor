#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/ident_base.h"

// adds a flag of the chapter that is loaded. its bit keeps what the save has for it
void EventFlagRegist(EventFlagTable *FLAGS, char *NAME) {
  s32 i;
  for (i = EVENT_FLAG_COUNT - 1; i >= 0; i--) {
    if (FLAGS->NAMES[i] == NULL) {
      FLAGS->NAMES[i] = NAME;
      FLAGS->HASHES[i] = IdentHash(NAME);
      return;
    }
  }
}
