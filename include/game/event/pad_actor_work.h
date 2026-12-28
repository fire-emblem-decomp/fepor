#ifndef GAME_PAD_ACTOR_WORK_H
#define GAME_PAD_ACTOR_WORK_H

#include "game/system/proc_view.h"

// the process E_PadActor, which plays the recorded presses of a lesson
typedef struct PadActorWork {
  // the character of the next press
  s8 *NEXT;
  // set to 0, never read
  s32 F34;
  // for each press, and what is left of them
  u8 TICKS;
  u8 WAIT;
} PadActorWork;

PROC_VIEW(PadActorProc, PadActorWork)
#endif
