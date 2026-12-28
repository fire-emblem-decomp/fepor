// the help window (window/help.tpl, help_window.c): a frame with a hand beside the thing it explains, and either up to three
// lines of
// text or the stats and the text of an item. it slides to a new place, and out of the hand when it opens, in 8 ticks
#ifndef GAME_HELP_WINDOW_RECORD_H
#define GAME_HELP_WINDOW_RECORD_H
#include "game/item/item_slot.h"

// the flags. it is on its way out, and it has no hand
#define HELP_CLOSING 0x1
#define HELP_NO_HAND 0x2
// the mode of a note, red and gone with any button (HelpOpenNote)
#define HELP_NOTE 1

#define HELP_LINES 3
#define HELP_SLIDE_TICKS 8

typedef struct {
  u32 FLAGS;
  char LINES[HELP_LINES][0x40];
  struct ResFixHdr *TEXTURE;
  // the item it explains, NULL for a text
  ItemSlot *ITEM;
  // the ticks a slide still takes
  s32 TICKS;
  s32 LINE_COUNT;
  // of the widest line
  s32 TEXT_WIDTH;
  s16 KIND;
  u8 padDA[2];
  // where the hand is, where it comes from and where it goes
  f32 HAND_X;
  f32 HAND_Y;
  f32 HAND_FROM_X;
  f32 HAND_FROM_Y;
  f32 HAND_TO_X;
  f32 HAND_TO_Y;
  // the same for the corner and the size of the frame
  f32 FRAME_X;
  f32 FRAME_Y;
  f32 FROM_X;
  f32 FROM_Y;
  f32 TO_X;
  f32 TO_Y;
  f32 WIDTH;
  f32 HEIGHT;
  f32 FROM_WIDTH;
  f32 FROM_HEIGHT;
  f32 TO_WIDTH;
  f32 TO_HEIGHT;
  u8 pad124[4];
} Help8033AD68;

// layout check, a negative array size is a compile error
PORT_LAYOUT(Help8033AD68_layout_check,
  (sizeof(Help8033AD68) == 0x128 && PORT_OFFSET(Help8033AD68, TEXTURE) == 0xC4 &&
  PORT_OFFSET(Help8033AD68, KIND) == 0xD8 && PORT_OFFSET(Help8033AD68, TO_HEIGHT) == 0x120))

PORT_C_BEGIN
extern Help8033AD68 lbl_8033AD68;
// HELP_NO_HAND, as a number in memory
extern const u32 lbl_803770D4;
PORT_C_END
#endif
