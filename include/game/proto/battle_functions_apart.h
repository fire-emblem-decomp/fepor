// the functions of src/game/battle that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in battle_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_BATTLE_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_BATTLE_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/battle/battle_record.h"
#ifdef __cplusplus
extern "C" {
#endif
void BattleLogAdd(Battle8033AEACLog *LOG, s32 EVENT, s8 ARG);
#ifdef __cplusplus
}
#endif
#endif
