// the script flags: 96 names with their hashes and a bit each, which are saved. a name of the startup script (global) takes the
// first free place from the front and stays, a name of a chapter script (regist) the last one and goes with the chapter
#ifndef GAME_EVENT_FLAG_TABLE_H
#define GAME_EVENT_FLAG_TABLE_H

#define EVENT_FLAG_COUNT 96

typedef struct EventFlagTable {
  char *NAMES[EVENT_FLAG_COUNT];
  u32 HASHES[EVENT_FLAG_COUNT];
  u8 BITS[EVENT_FLAG_COUNT / 8];
} EventFlagTable;

static inline void event_flag_set(EventFlagTable *FLAGS, s32 INDEX) {
  FLAGS->BITS[INDEX >> 3] |= 1 << (INDEX & 7);
}

static inline void event_flag_clear(EventFlagTable *FLAGS, s32 INDEX) {
  FLAGS->BITS[INDEX >> 3] &= ~(1 << (INDEX & 7));
}

static inline u8 event_flag_is_set(EventFlagTable *FLAGS, s32 INDEX) {
  return (FLAGS->BITS[INDEX >> 3] & (1 << (INDEX & 7))) != 0;
}

#endif
