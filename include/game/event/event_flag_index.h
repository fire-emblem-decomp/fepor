// the place of a script flag by its name, -1 for a name no script has registered
#ifndef GAME_EVENT_FLAG_INDEX_H
#define GAME_EVENT_FLAG_INDEX_H

#include "game/event/event_flag_table.h"
#include "game/proto/ident_base.h"

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
int strcmp(const char *, const char *);
PORT_C_END
#endif

static inline s32 event_flag_index(EventFlagTable *FLAGS, const char *NAME) {
  u32 HASH = IdentHash((char *)NAME);
  s32 i;
  for (i = 0; i < EVENT_FLAG_COUNT; i++) {
    if (HASH == FLAGS->HASHES[i] && strcmp(FLAGS->NAMES[i], NAME) == 0) {
      return i;
    }
  }
  return -1;
}

#endif
