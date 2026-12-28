// global option and mode flag word, many files set and clear single bits (0x4, 0x10, 0x20, 0x20000, 0x40000)
// a picture takes 20 ms with DISPLAY_PAL and without DISPLAY_PAL_60
#ifndef GAME_DISPLAY_FLAGS_H
#define GAME_DISPLAY_FLAGS_H

// a picture took too long: the main loop leaves the next one out, so the game keeps its speed (DISPLAY_NEVER_DROP keeps it in)
#define DISPLAY_DROP_NOW 0x2
#define DISPLAY_DROP_NEXT 0x4
#define DISPLAY_NEVER_DROP 0x8
// two retraces for each picture
#define DISPLAY_TWO_RETRACES 0x1
// the player has picked between the modes below. after a reset the game goes on in the one it had, and doesn't ask
#define DISPLAY_PICKED 0x10
#define DISPLAY_DONT_ASK 0x20
// the pick for an ntsc television and the one for a pal television
#define DISPLAY_PROGRESSIVE 0x40
#define DISPLAY_60_HZ 0x100
// what the television takes (DisplayInit)
#define DISPLAY_NTSC 0x10000
#define DISPLAY_PAL 0x20000
#define DISPLAY_PAL_60 0x40000
#define DISPLAY_MPAL 0x80000

PORT_C_BEGIN
extern u32 lbl_80376554;
PORT_C_END
#endif
