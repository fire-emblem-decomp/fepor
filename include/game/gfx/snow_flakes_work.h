// the processes of falling snow, three flakes each (weather_2d.c)
#ifndef GAME_SNOW_FLAKES_WORK_H
#define GAME_SNOW_FLAKES_WORK_H

#include "game/system/proc_view.h"

#define FLAKES_IN_PROCESS 3

// the place and the steps are 16.16 numbers
typedef struct SnowParticle {
  // below 0 once it has left the screen
  s16 LIFE;
  u8 SIZE;
  // how solid it is
  s8 COLOR;
  u32 X;
  s32 Y, STEP_X, STEP_Y;
} SnowParticle;

typedef struct SnowParticlesWork {
  SnowParticle PARTICLES[FLAKES_IN_PROCESS];
} SnowParticlesWork;

PROC_VIEW(SnowParticlesProc, SnowParticlesWork)

#endif
