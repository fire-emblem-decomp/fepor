// what the game tells itself through a reset, in the code of OSResetSystem (GameReset). OSGetResetCode gives it back with the top
// bit set
#ifndef GAME_RESET_CODE_H
#define GAME_RESET_CODE_H

// the mode the player has picked for an ntsc television, or that the question comes up again
#define RESET_PROGRESSIVE 0x1
#define RESET_ASK_NTSC 0x2
// the same for a pal television
#define RESET_60_HZ 0x10
#define RESET_ASK_PAL 0x20
// the samples of the common bank are still at the end of the memory
#define RESET_SAMPLES_KEPT 0x100
// the logos haven't been shown to the end
#define RESET_SHOW_LOGOS 0x10000
// a Language
#define RESET_LANGUAGE_SHIFT 20

#endif
