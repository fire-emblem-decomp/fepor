#ifndef GAME_FOOTPRINTS_WORK_H
#define GAME_FOOTPRINTS_WORK_H

#include "game/system/proc_view.h"

struct GNode;

// the footprints of a horse or a beast in the battle scene (E_FootProc)
typedef struct FootEffectWork {
  struct GNode *MODEL;
  // of its four feet: how low each has been since it was up last
  f32 HEIGHTS[4];
  // a PartPool with the prints
  void *POOL;
} FootEffectWork;

PROC_VIEW(FootEffectProc, FootEffectWork)

#endif
