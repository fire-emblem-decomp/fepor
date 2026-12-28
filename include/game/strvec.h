// msl vector headers (capacity, size, data) for the two element types the option reader uses
#ifndef GAME_STRVEC_H
#define GAME_STRVEC_H
#include "game/strraw.h"
typedef struct StrVec {
  s32 cap;
  s32 size;
  StrRaw *data;
} StrVec;

typedef struct IntVec {
  s32 cap;
  s32 size;
  s32 *data;
} IntVec;
#endif
