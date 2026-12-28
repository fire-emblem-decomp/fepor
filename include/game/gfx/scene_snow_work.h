// the process "E_S2D", which lets it snow over a scene (weather_2d.c)
#ifndef GAME_SCENE_SNOW_WORK_H
#define GAME_SCENE_SNOW_WORK_H

#include "game/system/proc_view.h"

typedef struct SnowEmitterWork {
  // how many ticks pass for new flakes, and how many are left
  f32 RATE;
  f32 COUNTDOWN;
} SnowEmitterWork;

PROC_VIEW(SnowEmitterProc, SnowEmitterWork)

#endif
