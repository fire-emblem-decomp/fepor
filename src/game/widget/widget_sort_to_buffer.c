#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/merge_iter.h"

extern "C" {

s32 WidgetSortIsBelow(void *COMPARE, sptr LEFT, sptr RIGHT);
void WidgetSortSwap(MergeT *LEFT, MergeT *RIGHT);
void WidgetSortInsertion(MergeT *FIRST, MergeT *LAST, Cmp COMPARE);
s32 WidgetSortBufferDistance(const It *LAST, const It *FIRST);
ItR WidgetSortBufferAdvance(const It &FROM, s32 COUNT);
void WidgetSortToBuffer(MergeT *FIRST, MergeT *LAST, It BUFFER, Cmp COMPARE);
void WidgetSortInPlace(MergeT *FIRST, MergeT *LAST, It BUFFER, It BUFFER_END, Cmp COMPARE);
void **WidgetSortMergeFromBuffer(It FIRST1, It LAST1, It FIRST2, It LAST2, MergeT *RESULT, Cmp COMPARE);
void WidgetSortMergeInPlace(MergeT *FIRST, MergeT *MIDDLE, MergeT *LAST, Cmp COMPARE, s32 COUNT1, s32 COUNT2, It BUFFER, It BUFFER_END);
ItR WidgetSortMergeToBuffer(MergeT *FIRST1, MergeT *LAST1, MergeT *FIRST2, MergeT *LAST2, It RESULT, Cmp COMPARE);
}

static inline s32 is_below(MergeT LEFT, MergeT RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

static inline void insertion_sort(MergeT *FIRST, MergeT *LAST) {
  MergeT *I;
  MergeT WIDGET;
  MergeT *BEFORE;
  MergeT *HOLE;

  if (FIRST == LAST) {
    return;
  }
  for (I = FIRST + 1; I < LAST; I++) {
    WIDGET = *I;
    BEFORE = I;
    HOLE = I;
    for (; FIRST < HOLE && is_below(WIDGET, *--BEFORE); HOLE--) {
      *HOLE = *BEFORE;
    }
    *HOLE = WIDGET;
  }
}

static inline It copy(MergeT *FIRST, MergeT *LAST, It RESULT) {
  for (; FIRST != LAST; ++FIRST, ++RESULT) {
    *RESULT = *FIRST;
  }
  return RESULT;
}

static inline It copy_reversed(MergeT *FIRST, MergeT *LAST, It RESULT) {
  while (FIRST != LAST) {
    *RESULT = *--LAST;
    ++RESULT;
  }
  return RESULT;
}

static inline void sort_in_place(MergeT *FIRST, MergeT *LAST, It BUFFER, It BUFFER_END, Cmp COMPARE) {
  s32 COUNT = LAST - FIRST;
  if (COUNT <= 1) {
    return;
  }
  if (COUNT == 2) {
    if ((u8)WidgetSortIsBelow(&COMPARE, (sptr)LAST[-1], (sptr)*FIRST)) {
      WidgetSortSwap(FIRST, LAST - 1);
    }
  } else if (COUNT <= 20) {
    WidgetSortInsertion(FIRST, LAST, COMPARE);
  } else {
    MergeT *MIDDLE = FIRST + COUNT / 2;
    s32 HALF = COUNT / 2;
    if (COUNT <= WidgetSortBufferDistance(&BUFFER_END, &BUFFER)) {
      WidgetSortToBuffer(FIRST, MIDDLE, BUFFER, COMPARE);
      WidgetSortToBuffer(MIDDLE, LAST, WidgetSortBufferAdvance(BUFFER, HALF), COMPARE);
      WidgetSortMergeFromBuffer(BUFFER, WidgetSortBufferAdvance(BUFFER, HALF), WidgetSortBufferAdvance(BUFFER, HALF), WidgetSortBufferAdvance(BUFFER, COUNT), FIRST, COMPARE);
    } else {
      WidgetSortInPlace(FIRST, MIDDLE, BUFFER, BUFFER_END, COMPARE);
      WidgetSortInPlace(MIDDLE, LAST, BUFFER, BUFFER_END, COMPARE);
      WidgetSortMergeInPlace(FIRST, MIDDLE, LAST, COMPARE, MIDDLE - FIRST, LAST - MIDDLE, BUFFER, BUFFER_END);
    }
  }
}

// sorts a range into the buffer, the range itself is used up on the way
extern "C" void WidgetSortToBuffer(MergeT *FIRST, MergeT *LAST, It BUFFER, Cmp COMPARE) {
  s32 COUNT = LAST - FIRST;
  if (COUNT <= 0) {
    return;
  }
  if (COUNT == 1) {
    {
      TmpVec *OWNER = BUFFER.v;
      MergeT *PLACE = BUFFER.p;
      It RESULT;
      RESULT.p = PLACE;
      RESULT.v = OWNER;
      It &AT = RESULT;
      AT = *FIRST;
    }
    return;
  }
  if (COUNT == 2) {
    if (is_below(LAST[-1], *FIRST)) {
      copy_reversed(FIRST, LAST, BUFFER);
    } else {
      copy(FIRST, LAST, BUFFER);
    }
    return;
  }
  if (COUNT <= 20) {
    insertion_sort(FIRST, LAST);
    copy(FIRST, LAST, BUFFER);
    return;
  }
  {
    s32 HALF = COUNT / 2;
    MergeT *MIDDLE = FIRST + HALF;
    sort_in_place(FIRST, MIDDLE, BUFFER, BUFFER + HALF, COMPARE);
    sort_in_place(MIDDLE, LAST, BUFFER + HALF, BUFFER + COUNT, COMPARE);
    WidgetSortMergeToBuffer(FIRST, MIDDLE, MIDDLE, FIRST + COUNT, BUFFER, COMPARE);
  }
}
