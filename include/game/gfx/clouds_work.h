// the process "E_C2D", clouds that pass over the whole screen (weather_2d.c)
#ifndef GAME_CLOUDS_WORK_H
#define GAME_CLOUDS_WORK_H

#include "game/system/proc_view.h"

// MODE, how a layer goes with the picture behind it
#define CLOUDS_COVER 0
#define CLOUDS_ADD 1
#define CLOUDS_SUBTRACT 2

// how far it has moved in eighths of a pixel, how far it goes in a tick, and its colour
typedef struct CloudLayer {
  s16 X, Y;
  s8 STEP_X, STEP_Y;
  u8 R, G, B, ALPHA;
  u8 MODE;
  u8 PAD;
} CloudLayer;

typedef struct CloudWork {
  CloudLayer LAYERS[2];
  f32 DEPTH;
} CloudWork;

PROC_VIEW(CloudProc, CloudWork)

#endif
