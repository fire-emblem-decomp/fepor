#ifndef GAME_WEATHER_TABLES_H
#define GAME_WEATHER_TABLES_H

#include "game/vec3.h"
#include "game/gxcolor.h"

// how the picture of the clouds is thrown on the ground: from above
typedef struct WeatherCamera8027E2B8 {
#ifdef __MWERKS__
  u8 pad0[0xC];
#else
  char *names[3];
#endif
  Vec at;
  Vec eye;
  Vec up;
} WeatherCamera8027E2B8;

// the corners of the screen and their colours, for the sandstorm
typedef struct WeatherPositions8027E2E8 {
  Vec v[4];
} WeatherPositions8027E2E8;

typedef struct WeatherColors8027E318 {
  GXColor c[4];
} WeatherColors8027E318;

PORT_C_BEGIN
extern WeatherCamera8027E2B8 lbl_8027E2B8;
extern const WeatherPositions8027E2E8 lbl_8027E2E8;
extern const WeatherColors8027E318 lbl_8027E318;
// three times (0, 0, 0)
extern Vec lbl_8027E328;
extern Vec lbl_8027E334;
extern Vec lbl_8027E340;
PORT_C_END
#endif
