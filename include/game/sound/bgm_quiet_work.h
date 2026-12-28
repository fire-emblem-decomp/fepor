#ifndef GAME_BGM_QUIET_WORK_H
#define GAME_BGM_QUIET_WORK_H

#include "game/system/proc_view.h"

typedef struct SoundFadeWork {
  f32 TIME;
  f32 DURATION;
  f32 FROM;
} SoundFadeWork;

PROC_VIEW(SoundFadeProc, SoundFadeWork)
PORT_LAYOUT(SoundFadeWorkLayout,
  PORT_OFFSET(SoundFadeProc, W.TIME) == 0x30 &&
  PORT_OFFSET(SoundFadeProc, W.DURATION) == 0x34 &&
  PORT_OFFSET(SoundFadeProc, W.FROM) == 0x38)

#endif
