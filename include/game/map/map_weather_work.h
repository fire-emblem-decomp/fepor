#ifndef GAME_MAP_WEATHER_WORK_H
#define GAME_MAP_WEATHER_WORK_H

#include "game/system/proc_view.h"
#include "game/vec3.h"

// the process E_MapWeather
typedef struct MapWeatherWork {
  // E_MapWeatherBridge, which does nothing itself. the effects are children of it
  Proc802B0BB8 *BRIDGE;
  // the MapWeather the effects were started for
  s32 KIND;
  // set to 0 and 1, never read
  Vec POS;
  f32 F44;
  // how far the waves lift a ship now, in tiles
  f32 WAVE_HEIGHT;
} MapWeatherWork;

PROC_VIEW(MapWeatherProc, MapWeatherWork)

#endif
