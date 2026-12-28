// the tiles where the player can deploy units, F544 and F545 of the game's state. a list keeps the distance it has in there
#ifndef GAME_SALLY_PLACES_H
#define GAME_SALLY_PLACES_H
#ifdef __MWERKS__
#define SALLY_LIST_PAD 0x544
#else
#include "game/map/game_state.h"
// the count and the tiles are typed fields of the global state, the host struct is larger than the native one
#define SALLY_LIST_PAD PORT_OFFSET(Glb8033A708, F544)
#endif
typedef struct SallyPlace {
  u8 X, Y;
} SallyPlace;
typedef struct SallyList {
  u8 PAD[SALLY_LIST_PAD];
  s8 COUNT;
  SallyPlace PLACES[1];
} SallyList;
#endif
