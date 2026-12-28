#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

static inline void remove_chapter_names(EventFlagTable *FLAGS) {
  s32 i;
  for (i = EVENT_FLAG_COUNT - 1; i >= 0; i--) {
    if (FLAGS->NAMES[i] == NULL) {
      break;
    }
    FLAGS->NAMES[i] = NULL;
    FLAGS->HASHES[i] = 0;
  }
}

static inline void clear_unnamed(EventFlagTable *FLAGS) {
  s32 i;
  for (i = 0; i < EVENT_FLAG_COUNT; i++) {
    if (FLAGS->NAMES[i] == NULL) {
      event_flag_clear(FLAGS, i);
    }
  }
}

// for a new game: only the names of the flags all chapters share stay, and none is set
void EventFlagsNewGame(EventFlagTable *FLAGS) {
  u32 i;
  for (i = 0; i < EVENT_FLAG_COUNT / 8; i++) {
    FLAGS->BITS[i] = 0;
  }
  remove_chapter_names(FLAGS);
  clear_unnamed(FLAGS);
}
