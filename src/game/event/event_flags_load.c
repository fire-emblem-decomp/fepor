#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/save_functions.h"

// reads the flags from a save, without their names
void EventFlagsLoad(EventFlagTable *FLAGS, void *SAVE) {
  s32 i;
  for (i = 0; i < EVENT_FLAG_COUNT / 8; i++) {
    FLAGS->BITS[i] = StreamGetU8(SAVE);
  }
}
