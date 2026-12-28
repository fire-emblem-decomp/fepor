// msl vector headers (capacity, size, data) with unsigned counts, as WordVectorInsert, WordVectorReserve and StrVectorInsert use them.
// strvec.h has the same layout with signed counts
#ifndef GAME_MSL_VECTORS_H
#define GAME_MSL_VECTORS_H
#include "game/strraw.h"

typedef struct VecU800CA428 {
  u32 CAP;
  u32 SIZE;
  u32 *DATA;
} VecU800CA428;

typedef struct VecStr800CA9F0 {
  u32 CAP;
  u32 SIZE;
  StrRaw *DATA;
} VecStr800CA9F0;

PORT_LAYOUT(VecU800CA428SizeCheck, sizeof(VecU800CA428) == 0xC)
PORT_LAYOUT(VecStr800CA9F0SizeCheck, sizeof(VecStr800CA9F0) == 0xC)
#endif
