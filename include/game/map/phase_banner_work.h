#ifndef GAME_PHASE_BANNER_WORK_H
#define GAME_PHASE_BANNER_WORK_H

#include "game/system/proc_view.h"

// the banner of a phase (E_PhaseChange). OFFSET is worked out, but nothing reads it

typedef struct PhaseChangeWork {
  s32 TIMER;
  s32 ALPHA;
  f32 OFFSET;
  f32 F3C;
  u8 PAD40[0x4];
  s32 DURATION;
  // how long it stays between the fades
  s32 TIMEOUT;
  Proc802B0BB8 *EFFECT;
} PhaseChangeWork;

PROC_VIEW(PhaseChangeProc, PhaseChangeWork)
#endif
