#ifndef GAME_MU_EFFECT_WORK_H
#define GAME_MU_EFFECT_WORK_H

#include "game/system/proc_view.h"
#include "game/map/mu_effect_data.h"

typedef struct MuEffectWork {
  MuEffectData *DATA;
  u8 PAD34[4];
  s64 TIME;
} MuEffectWork;

PROC_VIEW(MuEffectProc, MuEffectWork)

typedef struct MuShootWork {
  MuEffectProc *EFFECT;
  Vec FROM;
  Vec TO;
  f32 DURATION;
  f32 ELAPSED;
} MuShootWork;

PROC_VIEW(MuShootProc, MuShootWork)

typedef struct MuEffectSoundPopWork {
  u8 PAD30[0x30];
  s32 REMAINING;
} MuEffectSoundPopWork;

PROC_VIEW(MuEffectSoundPopProc, MuEffectSoundPopWork)
#endif
