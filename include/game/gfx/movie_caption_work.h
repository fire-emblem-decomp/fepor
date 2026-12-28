// the process "E_MovieCaption", the words under a movie (movie_caption.c). MovieCaptionData.bin has them: a count, then a row for each
// movie with its name and where its captions are. a caption is a message key, the time it comes and the time it goes in
// milliseconds, and how it shows. a 0 ends the list
#ifndef GAME_MOVIE_CAPTION_WORK_H
#define GAME_MOVIE_CAPTION_WORK_H

#include "game/system/proc_view.h"

#define CAPTION_LINES 16
#define CAPTION_LINE_LENGTH 0x80

// MODE, the other ones roll up from below
#define CAPTION_STANDS 0

typedef struct CaptionLines {
  // ticks of the movie
  u32 START, END;
  u32 MODE;
  f32 X, Y;
  u32 COUNT;
  // how long a rolling one has been there, and how solid it is
  u32 TICK;
  s32 ALPHA;
  char *LINES[CAPTION_LINES];
  // a line on its way to the screen
  struct CaptionQuad *QUAD;
} CaptionLines;

typedef struct MovieCaptionWork {
  // of the movie
  char NAME[0x18];
  // the file, and where it is read
  PORT_BE32(u32) *BASE;
  PORT_BE32(u32) *CURSOR;
  u32 ENTRY_COUNT;
  s32 INDEX;
  u32 FRAME;
  char *TEXT;
  // the movie has no captions
  u32 SKIP;
  CaptionLines *LINES;
} MovieCaptionWork;

PROC_VIEW(MovieCaptionProc, MovieCaptionWork)

#endif
