// the functions of src/game/ai that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in ai_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_AI_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_AI_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
s32 ArmyGetOrderY(u8 *ARMY);
s32 ArmyGetOrderX(u8 *ARMY);
s32 AiScoreNeighbours(Unit802BB9C4 *UNIT, s32 X, s32 Y);
s32 AiScoreTerrain(Unit802BB9C4 *UNIT, s8 X, s8 Y);
void AiSetDecision(u8 MIND, s8 X, s8 Y, void *TARGET, s8 TARGET_X, s8 TARGET_Y, s8 SLOT, u8 VALUE, u8 VALUE2);
#ifndef __MWERKS__
typedef void *AiSortEntry;
typedef s32 (*AiSortCompare)(void *, void *);
void AiSort(AiSortEntry *FIRST, AiSortEntry *LAST, AiSortCompare COMPARE);
void AiSortMedian(AiSortEntry *A, AiSortEntry *B, AiSortEntry *C, AiSortCompare COMPARE);
void AiSortShort(AiSortEntry *FIRST, AiSortEntry *LAST, AiSortCompare COMPARE);
#endif
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_AI_FUNCTIONS_APART_H_CPP)
#define INCLUDE_GAME_PROTO_AI_FUNCTIONS_APART_H_CPP
#include "game/widget/widget_order.h"
extern "C" {
bool AiMustKeepOffTile(s8 X, s8 Y);
#ifdef __MWERKS__
void AiSortMedian(s32 *arg0, s32 *arg1, s32 *arg2, bool (*comp)(s32, s32));
void AiSortShort(s32 *first, s32 *last, Cmp cmp);
#endif
}
#endif
