// a window of a conversation: up to four lines of text, which scroll
#ifndef GAME_TALK_WINDOW_WORK_H
#define GAME_TALK_WINDOW_WORK_H

#include "game/system/proc_view.h"

struct T_80109490;

typedef struct TalkCell {
  char TEXT[0x40];
  char *CURSOR;
} TalkCell;

#define TALK_CELLS 5

typedef struct TalkWindowWork {
  // the lines, used in turn
  TalkCell *CELLS[TALK_CELLS];
  s8 LINE_HEIGHT;
  // how many fit into the window
  s8 LINE_COUNT;
  // the line at the top and the one that is written, both only go up
  s8 FIRST;
  s8 LAST;
  // how far it has scrolled, in pixels, and the ticks that takes for a line
  u8 OFFSET_Y;
  u8 STEP;
  u8 SIZE;
  u8 FONT;
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;
  s16 SCISSOR[4];
  // the picture that blinks while it waits for a button, by its key
  u32 RECT_KEY;
  s16 RECT_X;
  s16 RECT_Y;
  // its frame
  struct T_80109490 *RECT;
  u8 ALPHA;
  u8 BRIGHTNESS;
  // the place of the face it is as bright as, -1 for none
  s8 SLOT;
  // its frame gets as wide as the text needs
  u8 FITS_TEXT;
} TalkWindowWork;

PROC_VIEW(TalkWindowProc, TalkWindowWork)
PORT_LAYOUT(TalkWindowWorkLayout, PORT_OFFSET(TalkWindowProc, W.CELLS) == 0x30 &&
  PORT_OFFSET(TalkWindowProc, W.RECT_KEY) == 0x5C && PORT_OFFSET(TalkWindowProc, W.RECT) == 0x64 &&
  PORT_OFFSET(TalkWindowProc, W.ALPHA) == 0x68)

#endif
