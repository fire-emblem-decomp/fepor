#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

// takes the flags of a chapter out, names and bits
void EventFlagsLeaveChapter(EventFlagTable *FLAGS) {
  s32 i;
  for (i = EVENT_FLAG_COUNT - 1; i >= 0; i--) {
    if (FLAGS->NAMES[i] == NULL) {
      break;
    }
    FLAGS->NAMES[i] = NULL;
    FLAGS->HASHES[i] = 0;
  }
  for (i = 0; i < EVENT_FLAG_COUNT; i++) {
    if (FLAGS->NAMES[i] == NULL) {
      event_flag_clear(FLAGS, i);
    }
  }
}
