#ifndef GAME_MAP_SAND_STORM_WORK_H
#define GAME_MAP_SAND_STORM_WORK_H

#include "game/system/proc_view.h"
#include "game/vec3.h"

// the process E_MapSandStorm: two layers of a picture over the whole screen
typedef struct WeatherHazeWork {
  u8 PAD30[8];
  // in pixels a tick
  f32 DRIFT_X;
  f32 DRIFT_Y;
  u8 PAD40[9];
  // set to 0x40, never read
  u8 OPACITY;
  u8 PAD4A[2];
  // it belongs to a blizzard, which has a sound of its own
  u8 IN_BLIZZARD;
  u8 IN_BATTLE;
  u8 PAD4E[2];
  // where each layer is
  f32 U[2];
  f32 V[2];
  // what the camera looked at in the last tick
  Vec LAST_AT;
  struct ResFixHdr *TEXTURE;
} WeatherHazeWork;

PROC_VIEW(WeatherHazeProc, WeatherHazeWork)

#endif
