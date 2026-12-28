// the functions of src/game/event that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in event_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_EVENT_FUNCTIONS_APART_2_H
#define INCLUDE_GAME_PROTO_EVENT_FUNCTIONS_APART_2_H
#include "m2c/port.h"
#include "game/system/proc_record.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Proc802B0BB8;
void TalkOpen(char *KEY, Proc802B0BB8 *PARENT);
#ifdef __cplusplus
}
#endif
#endif
