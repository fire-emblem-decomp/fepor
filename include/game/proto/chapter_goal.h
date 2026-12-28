// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_CHAPTER_GOAL_H
#define INCLUDE_GAME_PROTO_CHAPTER_GOAL_H
#include "m2c/port.h"
#include "game/system/database_tables.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Tbl803754A4;
void *ChapterGoal(Tbl803754A4 *CHAPTER, s32 INDEX);
#ifdef __cplusplus
}
#endif
#endif
