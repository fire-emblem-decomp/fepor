#ifndef GAME_WATER_WAVE_WORK_H
#define GAME_WATER_WAVE_WORK_H

#include "game/system/proc_view.h"

// the process E_WaterWave, which lifts and lowers a ship
typedef struct WeatherPulseWork {
  // in tiles
  f32 HEIGHT;
  f32 STEP;
  u8 PAD38[0x14];
  // 0 to 1000 for one wave, STEP is added on every tick
  f32 PHASE;
} WeatherPulseWork;

PROC_VIEW(WeatherPulseProc, WeatherPulseWork)

#endif
