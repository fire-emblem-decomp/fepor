#ifndef GAME_SNOWFLAKE_H
#define GAME_SNOWFLAKE_H

#include "game/vec3.h"

// a snowflake, in a PartPool
typedef struct Part {
  struct Part *next;
  struct Part *prev;
  // in ticks
  s16 AGE;
  s16 LIFE;
  u8 ALPHA;
  u8 PADD;
  // what it moves in a tick besides the wind, in 256ths
  s16 DRIFT[3];
  Vec POSITION;
} Snowflake;

PORT_LAYOUT(SnowflakeLayout, sizeof(Snowflake) == 0x20 && PORT_OFFSET(Snowflake, POSITION) == 0x14)

#endif
