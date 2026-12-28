#ifndef GAME_MOVIE_ROOM_WORK_H
#define GAME_MOVIE_ROOM_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"

// how many movies there are, in rows of three
#define MOVIES 6
#define MOVIES_IN_ROW 3

// how many ticks the cursor takes to the next one
#define MOVIE_CURSOR_TICKS 4

// a movie plays, so the room isn't drawn
#define MOVIE_ROOM_HIDDEN 0x1

typedef struct MovieRoomCell {
  s16 X;
  s16 Y;
  // its brightness, which goes up to 0x80 while the cursor is on it
  s16 BRIGHTNESS;
  u8 SELECTED;
  u8 PAD7;
} MovieRoomCell;

typedef struct MovieRoomMenu {
  u32 FLAGS;
  s32 SELECTED;
  s16 CURSOR_X;
  s16 CURSOR_Y;
  // the ticks the cursor still needs from FROM to TO
  s16 MOVE_TICKS;
  s16 FROM_X;
  s16 FROM_Y;
  s16 TO_X;
  s16 TO_Y;
  s16 GRID_X;
  s16 GRID_Y;
  MovieRoomCell CELLS[6];
  u8 PAD4A[2];
  // window/movieroom.tpl
  ResFixHdr *PICTURES;
  // the line at the bottom that says what the buttons do
  char HINTS[0x40];
  u8 PAD90[0x20];
} MovieRoomMenu;

typedef struct MovieRoomWork {
  MovieRoomMenu *MENU;
} MovieRoomWork;

PORT_LAYOUT(MovieRoomMenuSize, sizeof(MovieRoomMenu) == 0xB0)
PROC_VIEW(MovieRoomProc, MovieRoomWork)

#endif
