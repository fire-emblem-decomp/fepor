#ifndef GAME_MAP_RAIN_WORK_H
#define GAME_MAP_RAIN_WORK_H

#include "game/system/proc_view.h"

// a splash on the ground, in 256ths of a tile
typedef struct RainSplash {
  s16 X;
  s16 Y;
  s16 HEIGHT;
} RainSplash;

// a drop is a line of one tile, in 256ths of a tile
typedef struct RainPoint {
  s16 X;
  s16 HEIGHT;
  s16 Y;
} RainPoint;

typedef struct RainDrop {
  RainPoint TOP;
  RainPoint BOTTOM;
} RainDrop;

// all drops, turned around the middle of the map and on their way down
typedef struct RainLayer {
  // in degrees
  f32 ANGLE;
  // in tiles, below 0 it has reached the ground
  f32 HEIGHT;
} RainLayer;

// every splash is drawn for 8 ticks
#define SPLASH_TICKS 8

// the process E_KanekoRain: the same 256 drops in 16 layers that fall one after the other, and splashes
typedef struct WeatherRainWork {
  u8 PAD30[0x1C];
  // the layers start at all heights
  u8 FIRST_TICK;
  // a battle, whose ground is flat and stays in view
  u8 IN_BATTLE;
  s8 SCALE;
  // how strong the rain is, in percent
  s8 STRENGTH;
  s8 MAP_WIDTH;
  s8 MAP_HEIGHT;
  u8 LAYER_COUNT;
  u8 PAD53;
  // in one tick
  u16 SPLASH_COUNT;
  u16 DROP_COUNT;
  struct ResFixHdr *TEXTURE;
  // one row for each of SPLASH_TICKS
  RainSplash *SPLASHES;
  RainDrop *DROPS;
  RainLayer *LAYERS;
} WeatherRainWork;

PROC_VIEW(WeatherRainProc, WeatherRainWork)

#endif
