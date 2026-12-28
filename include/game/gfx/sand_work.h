// the process "E_Sand", sand that blows over a scene (weather_2d.c)
#ifndef GAME_SAND_WORK_H
#define GAME_SAND_WORK_H

#include "game/system/proc_view.h"

// how far it has moved in eighths of a pixel, how far it goes in a tick, and how solid it is at the top and at the bottom
typedef struct SandLayer {
  s16 X, Y;
  s16 STEP_X, STEP_Y;
  u8 TOP_ALPHA, BOTTOM_ALPHA;
} SandLayer;

typedef struct SandWork {
  SandLayer LAYERS[2];
  f32 DEPTH;
} SandWork;

PROC_VIEW(SandProc, SandWork)

#endif
