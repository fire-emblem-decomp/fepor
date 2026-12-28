// the functions of src/game/screen that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_SCREEN_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_SCREEN_FUNCTIONS_H
#include "m2c/port.h"
#include "game/map/game_state.h"
#include "game/screen/chapter_records_work.h"
#include "game/screen/unit_records_work.h"
#ifdef __cplusplus
extern "C" {
#endif
struct TutorialEntry;
u8 TrialTotalRank(Glb8033A708 *STATE);
s32 TrialPowerRank(void *GLOBAL);
s32 TrialSurvivalRank(Glb8033A708 *STATE);
u8 TrialTacticsRank(Glb8033A708 *STATE);
void TutorialHeadingConstruct(struct TutorialEntry *ENTRY);
void UnitRecordListInit(IndividualWarRecordList *LIST);
void UnitRecordListMerge(IndividualWarRecordList *LIST, IndividualWarRecordList *OTHER, WarRecordLess LESS);
void ChapterRecordClear(WarRecordVector *VECTOR);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_SCREEN_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_SCREEN_FUNCTIONS_H_CPP
extern "C" {
struct TutorialList;
struct RemoveHeadings;
struct ByOrder;
struct ByCategory;
struct ByLesson;
void LessonListSortByOrder(TutorialList *LIST, ByOrder ORDER);
void LessonListSortByCategory(TutorialList *LIST, ByCategory ORDER);
void LessonListSortByNumber(TutorialList *LIST, ByLesson ORDER);
void LessonListRemoveHeadings(TutorialList *LIST, RemoveHeadings);
#ifndef __MWERKS__
void UnitRecordListSplice(IndividualWarRecordList *LIST, WarRecordPlace POSITION, IndividualWarRecordList *OTHER);
#endif
}
#endif
