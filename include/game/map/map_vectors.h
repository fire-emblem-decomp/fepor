#ifndef GAME_MAP_VECTORS_H
#define GAME_MAP_VECTORS_H

#include "game/vec3.h"

// the vectors at 0x802733C0: start values of the map camera (V[5] to V[7]) and the tangents of a terrain tile (V[1] to V[4])
typedef struct Vectors802733C0 {
  Vec V[8];
} Vectors802733C0;

#endif
