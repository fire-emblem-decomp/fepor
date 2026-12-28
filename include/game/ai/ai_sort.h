// the sort that puts the units of an army in the order of their turns, a quick sort over a list of pointers
#ifndef GAME_AI_SORT_H
#define GAME_AI_SORT_H

#ifdef __MWERKS__
typedef s32 SortEntry;
#ifdef __cplusplus
typedef bool (*SortCompare)(s32, s32);
#else
typedef u8 (*SortCompare)(s32, s32);
#endif
#else
#include "game/proto/ai_functions_apart.h"
typedef AiSortEntry SortEntry;
typedef AiSortCompare SortCompare;
#endif

static inline void swap_entries(SortEntry *A, SortEntry *B) {
  SortEntry FIRST = *A;
  *A = *B;
  *B = FIRST;
}

#endif
