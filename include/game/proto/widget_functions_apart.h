// the functions of src/game/widget that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in widget_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/widget/widget_order.h"
#ifdef __cplusplus
extern "C" {
#endif
void CaptionSetText(void *arg0, void *arg1);
void *ListBoxGetValue(u8 *p, s32 i);
s32 ListBoxGetSelected(void *arg0);
u8 WidgetIsShown(void *arg0);
void WidgetGetLayerName(void *arg0, u8 *arg1);
void WidgetGetName(void *arg0, u8 *arg1);
void *WidgetDestroy(void *arg0, s16 arg1);
s32 WidgetSortIsBelow(void *COMPARE, sptr LEFT, sptr RIGHT);
void WidgetSortInsertion(void **FIRST, void **LAST, struct Cmp COMPARE);
s32 WidgetSortBufferDistance(s32 *LAST, s32 *FIRST);
void WidgetSortSwap(s32 *LEFT, s32 *RIGHT);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_APART_H_CPP)
#define INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_APART_H_CPP
#include "game/merge_iter.h"
#include "game/widget/drop_box_record.h"
extern "C" {
ItR WidgetSortMergeToBuffer(MergeT *FIRST1, MergeT *LAST1, MergeT *FIRST2, MergeT *LAST2, It RESULT, Cmp CMP);
void **WidgetSortMergeBackward(void **FIRST1, void **LAST1, It FIRST2, It LAST2, void **RESULT);
void **WidgetSortMergeFromBuffer(It FIRST1, It LAST1, It FIRST2, It LAST2, void **RESULT, Cmp COMPARE);
void WidgetSortToBuffer(MergeT *FIRST, MergeT *LAST, It BUFFER, Cmp COMPARE);
void WidgetSortBufferAdvance(It *ret, It a, s32 n);
Widget8011DB70 *DropBoxConstruct(Widget8011DB70 *BOX, void *SOURCE, void *CONFIG);
}
#endif
