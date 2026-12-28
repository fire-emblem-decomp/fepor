// the process of the lights that drift over a scene. they come from a point that goes round in a wide curve (weather_2d.c)
#ifndef GAME_DRIFTING_LIGHTS_WORK_H
#define GAME_DRIFTING_LIGHTS_WORK_H

#include "game/system/proc_view.h"

#define LIGHTS 1024

typedef struct DriftingLight {
  f32 X;
  f32 Y;
  // 256 is a full turn
  u8 DIRECTION;
  // in a 64th of a pixel a tick
  u8 SPEED;
  u8 PADA;
  // a random number nothing reads
  u8 FB;
  // the ticks it has left, 0 for a free one, and those it has been there
  s16 LIFE;
  s16 AGE;
} DriftingLight;

typedef struct OrbitTrailWork {
  DriftingLight *PARTICLES;
  // the point, and where it was a tick ago
  f32 X, Y;
  f32 PREV_X, PREV_Y;
  // 0x4000 is a full turn
  s16 ANGLE_X, ANGLE_Y;
  s8 STEP_X, STEP_Y;
  // draws the point and where it goes, for a look at it while the game was made
  u8 SHOW_ORIGIN;
  // new ones each tick, and their speed: BASE_SPEED and up to SPEED_RANGE more
  u8 COUNT;
  s8 BASE_SPEED, SPEED_RANGE;
  s8 F4E, F4F;
} OrbitTrailWork;

PROC_VIEW(OrbitTrailProc, OrbitTrailWork)

#endif
