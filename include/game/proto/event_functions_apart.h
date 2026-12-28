// the functions of src/game/event that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in event_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_EVENT_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_EVENT_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/event/event_flag_table.h"
#ifdef __cplusplus
extern "C" {
#endif
char *PersonGetSupportTalkKey(char **FIRST_ID, char **SECOND_ID, u8 RANK);
char *PersonGetTriangleTalkKey(char **PERSON_ID);
u8 EventFlagGet(EventFlagTable *FLAGS, char *NAME);
void TalkWindowSetPlace(void *NAME, s32 X, s32 Y, s32 WIDTH);
#ifdef __cplusplus
}
#endif
#endif
