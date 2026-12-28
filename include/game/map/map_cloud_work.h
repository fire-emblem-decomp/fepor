#ifndef GAME_MAP_CLOUD_WORK_H
#define GAME_MAP_CLOUD_WORK_H

#include "game/system/proc_view.h"

// the process E_MapCloud: a picture of clouds laid over the ground and the buildings. it moves by SPEED times the steps
typedef struct WeatherTextureWork {
  u8 PAD[4];
  f32 SPEED;
  f32 STEP_X;
  f32 STEP_Y;
  // set to 0, never read
  f32 F40;
  u8 PAD44[5];
  // 0 to 0x80, only counts how long the first and the last phase take
  u8 OPACITY;
  u8 PAD4A[2];
  // in tiles
  f32 X;
  f32 Y;
  struct ResFixHdr *TEXTURE;
} WeatherTextureWork;

PROC_VIEW(WeatherTextureProc, WeatherTextureWork)

#endif
