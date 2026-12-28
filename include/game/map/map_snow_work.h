#ifndef GAME_MAP_SNOW_WORK_H
#define GAME_MAP_SNOW_WORK_H

#include "game/system/proc_view.h"
#include "game/pool.h"
#include "game/vec3.h"

// the process E_MapSnow
typedef struct WeatherParticlesWork {
  u8 PAD30[4];
  // set to 0, never read
  f32 F34;
  // what a flake moves in a tick
  Vec WIND;
  u8 PAD44[4];
  // new flakes in a tick
  u8 PER_TICK;
  u8 OPACITY;
  u8 PAD4A[2];
  // the MapWeather: snow, light snow or a blizzard
  u8 KIND;
  // in ticks, a flake lives two to four times as long
  u8 LIFE;
  u8 FIRST_TICK;
  u8 PAD4F;
  f32 MAP_SCALE;
  struct ResFixHdr *TEXTURE;
  PartPool *POOL;
} WeatherParticlesWork;

PROC_VIEW(WeatherParticlesProc, WeatherParticlesWork)

#endif
