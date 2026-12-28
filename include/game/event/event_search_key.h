// what the search for an event of the chapter script goes by, lbl_80329FC0 (0x10 bytes): a tile and what a unit does on it
// for EVENT_POKE, two persons and their support rank for EVENT_YELL
#ifndef GAME_EVENT_SEARCH_KEY_H
#define GAME_EVENT_SEARCH_KEY_H
typedef struct Key80329FC0 {
  // -1 for any tile, and then the tile of the event that was found (EventGetX, EventGetY)
  union {
    s16 X;
    s16 RANK;
  };
  s16 Y;
  // a MindId, 0 for any
  s16 MIND;
  // the numbers of the two persons, from 1 on
  s16 FIRST;
  s16 SECOND;
  // a base conversation is only asked whether it is there (Check), not played
  u8 CHECKING;
  u8 padB[5];
} Key80329FC0;

// layout check, a negative array size is a compile error
PORT_LAYOUT(Key80329FC0_layout_check,
  (sizeof(Key80329FC0) == 0x10 && PORT_OFFSET(Key80329FC0, FIRST) == 6 && PORT_OFFSET(Key80329FC0, CHECKING) == 0xA))

PORT_C_BEGIN
extern Key80329FC0 lbl_80329FC0;
PORT_C_END
#endif
