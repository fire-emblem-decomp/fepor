// game state flag word at lbl_803753B0 (the sbss slot is 8 bytes, only the first word is used).
// many files set and test single bits, only those with a known meaning have a name
#ifndef GAME_GAME_FLAGS_H
#define GAME_GAME_FLAGS_H

// the player skips the event that runs, everything in it is over at once
#define EVENT_SKIPPED 0x1
// the player skips the talk that runs (talk_text.c)
#define TALK_SKIPPED 0x2
// sounds and music of a script stay out
#define EVENT_SILENT (EVENT_SKIPPED | TALK_SKIPPED)
// start doesn't skip the event
#define EVENT_NO_SKIP 0x4
// an event has handed the map over to the player and goes on later (SuspendEvent)
#define EVENT_SUSPENDED 0x10
// in a lesson the player presses the buttons, so the pad counts all the same
#define EVENT_PLAYER_PAD 0x20
// a lesson plays its recorded presses, those of the player don't count
#define EVENT_RECORDED_PAD 0x80
// a memory card is being written: the reset buttons wait, and the message about the disc does too
#define CARD_BUSY 0x100
// the tiles a unit can get to are shown (E_MoveLimitView)
#define MAP_SHOWS_REACH 0x400
// what is said doesn't go into the log of the conversation
#define TALK_NOT_LOGGED 0x800
// units can walk off the map (SetOutLink)
#define MAP_EDGE_OPEN 0x1000
// the last scenes: the pad is locked and all texts go on by themselves at one speed (BeginFinale)
#define EVENT_FINALE 0x2000
// the logos have been shown. a reset passes it on (GameReset)
#define LOGOS_SEEN 0x10000000

PORT_C_BEGIN
extern u32 lbl_803753B0;
PORT_C_END
#endif
