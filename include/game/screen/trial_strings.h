// the strings of the trial maps' two screens. their files stand on their own in the original, but all of them read this one pool
#ifndef GAME_TRIAL_STRINGS_H
#define GAME_TRIAL_STRINGS_H

PORT_C_BEGIN
extern char TRIAL_STRINGS[];
// the end of the pool from "E_TrialResult" on, a piece of its own in the data
extern char lbl_8028AA55[];
PORT_C_END

// the string at an offset into the pool, and what it says
#ifdef __MWERKS__
#define TRIAL_TEXT(OFFSET, TEXT) (TRIAL_STRINGS + (OFFSET))
#else
#define TRIAL_TEXT(OFFSET, TEXT) (TEXT)
#endif

#endif
