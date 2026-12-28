// the position list at lbl_802F99C0 (0x7D8 bytes): a count, a read cursor, then up to 100 entries of 0x14 bytes.
// KouhoListClear clears it, KouhoListAdd appends (and writes a -1 terminator byte after the last entry), KouhoListFind looks an entry
// up by x and y, KouhoListGet indexes it, KouhoListNext/KouhoListGetCurrent step and read the cursor and KouhoGetUnit maps the unit byte
// (an index into lbl_802BB9C4 plus one) to a unit. the prev/next links are only built by KouhoSelectorOpen's cursor code
#ifndef GAME_TARGET_LIST_H
#define GAME_TARGET_LIST_H
typedef struct Pos802F99C0 {
  s8 x;
  s8 y;
  u8 unit;
  // what the collector says about the place: an OPENS bit, a slot, a hit rate, a passenger or how many targets a shot hits
  s8 VALUE;
  // the place the cursor goes to with left, right, up and down
  struct Pos802F99C0 *prev;
  struct Pos802F99C0 *next;
  struct Pos802F99C0 *UP;
  struct Pos802F99C0 *DOWN;
} Pos802F99C0;

typedef struct List802F99C0 {
  s32 count;
  s32 cursor;
  Pos802F99C0 entries[100];
} List802F99C0;

// layout check, a negative array size is a compile error
PORT_LAYOUT(List802F99C0_layout_check,
  (sizeof(Pos802F99C0) == 0x14 && sizeof(List802F99C0) == 0x7D8 && PORT_OFFSET(Pos802F99C0, next) == 8))

PORT_C_BEGIN
extern List802F99C0 lbl_802F99C0;
PORT_C_END
#endif
