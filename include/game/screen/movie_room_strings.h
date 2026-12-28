// the strings of the movie room. its files stand on their own in the original, but all of them read this one pool
#ifndef GAME_MOVIE_ROOM_STRINGS_H
#define GAME_MOVIE_ROOM_STRINGS_H

PORT_C_BEGIN
extern char lbl_80289698[];
PORT_C_END

// the string at an offset into the pool, and what it says
#ifdef __MWERKS__
#define MOVIE_ROOM_TEXT(OFFSET, TEXT) (lbl_80289698 + (OFFSET))
#else
#define MOVIE_ROOM_TEXT(OFFSET, TEXT) (TEXT)
#endif

#endif
