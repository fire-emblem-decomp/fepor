// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_PERSON_GET_NAME_H
#define INCLUDE_GAME_PROTO_PERSON_GET_NAME_H
#include "m2c/port.h"
#ifdef __cplusplus
extern "C" {
#endif
void *PersonGetName(void *RECORD);
#ifdef __cplusplus
}
#endif
#endif
