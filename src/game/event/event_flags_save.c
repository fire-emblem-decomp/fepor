#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/stream_write.h"

void EventFlagsSave(EventFlagTable *FLAGS, void *SAVE) {
  s32 i;
  for (i = 0; i < EVENT_FLAG_COUNT / 8; i++) {
    StreamPutU8(SAVE, FLAGS->BITS[i]);
  }
}
