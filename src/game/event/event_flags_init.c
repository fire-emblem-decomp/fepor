#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

// empties the whole table, when the game starts
void EventFlagsInit(EventFlagTable *FLAGS) {
  u32 i;
  for (i = 0; i < EVENT_FLAG_COUNT; i++) {
    FLAGS->NAMES[i] = 0;
    FLAGS->HASHES[i] = 0;
  }
  for (i = 0; i < EVENT_FLAG_COUNT / 8; i++) {
    FLAGS->BITS[i] = 0;
  }
}
