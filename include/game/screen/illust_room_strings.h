// the strings of the illustration room. its files stand on their own in the original, but all of them read this one pool
#ifndef GAME_ILLUST_ROOM_STRINGS_H
#define GAME_ILLUST_ROOM_STRINGS_H

PORT_C_BEGIN
extern char lbl_802897D8[];
PORT_C_END

// the string at an offset into the pool, and what it says
#ifdef __MWERKS__
#define ILLUST_ROOM_TEXT(OFFSET, TEXT) (lbl_802897D8 + (OFFSET))
#else
#define ILLUST_ROOM_TEXT(OFFSET, TEXT) (TEXT)
#endif

#endif
