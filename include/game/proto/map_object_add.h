// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_MAP_OBJECT_ADD_H
#define INCLUDE_GAME_PROTO_MAP_OBJECT_ADD_H
#include "m2c/port.h"
#ifdef __cplusplus
extern "C" {
#endif
char *MapObjectAdd(char *LIST_BYTES, s8 X, s8 Y, u8 KIND, u8 ARGUMENT);
#ifdef __cplusplus
}
#endif
#endif
