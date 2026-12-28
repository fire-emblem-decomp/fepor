#ifndef GAME_MAP_VECTOR_TABLE_H
#define GAME_MAP_VECTOR_TABLE_H

#include "game/map/map_vectors.h"

#ifdef __MWERKS__
// the native code reaches the table as offsets from the string table before it
typedef struct Anchor80273350 {
  u8 PAD[0x70];
  Vectors802733C0 T;
} Anchor80273350;
extern Anchor80273350 lbl_80273350;
#define VECTORS_80273350 (&lbl_80273350)
#define VECTOR_80273350(G, I) ((G)->T.V[I])
#else
PORT_C_BEGIN
extern Vectors802733C0 lbl_802733C0;
PORT_C_END
typedef Vectors802733C0 Anchor80273350;
#define VECTORS_80273350 (&lbl_802733C0)
#define VECTOR_80273350(G, I) ((G)->V[I])
#endif

#endif
