#ifndef GAME_TERRAIN_VECTORS_H
#define GAME_TERRAIN_VECTORS_H

#include "game/vec3.h"

typedef struct {
  char *NAMES[7];
  Vec c1;
  Vec d1;
  Vec c2;
  Vec d2;
  Vec a1;
  Vec b1;
  Vec a2;
  Vec b2;
} TerrainVectors80271A78;

PORT_C_BEGIN
extern const TerrainVectors80271A78 lbl_80271A78;
PORT_C_END

#endif
