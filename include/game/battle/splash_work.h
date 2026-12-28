#ifndef GAME_SPLASH_WORK_H
#define GAME_SPLASH_WORK_H

#include "game/system/proc_view.h"
#include "game/gxcolor.h"

struct GNode;

// the splashes around the feet of an actor that stands in water (E_SplashProc)
typedef struct SplashEffectWork {
  s32 FRAME;
  // one for each time water splashes, the feet take turns
  s32 STEPS;
  // of the water, by the map
  GXColor COLOR;
  struct GNode *OWNER_MODEL;
  // has what all splashes share
  struct GNode *RENDER_MODEL;
  // a SplashParticlePool
  void *POOL;
} SplashEffectWork;

PROC_VIEW(SplashEffectProc, SplashEffectWork)

#endif
