#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/merge_iter.h"

typedef TmpVec Buf;

struct BIt {
  void **p;
  Buf *b;
  BIt() {}
  BIt(const BIt &o) : p(o.p), b(o.b) {}
  BIt &operator+=(s32 n) {
    p += n;
    return *this;
  }
  BIt operator+(s32 n) const {
    BIt t(*this);
    return t += n;
  }
};

extern "C" {

void WidgetSortToBuffer(void **FIRST, void **LAST, BIt BUFFER, Cmp COMPARE);
void **WidgetSortMergeFromBuffer(BIt FIRST1, BIt LAST1, BIt FIRST2, BIt LAST2, void **RESULT, Cmp COMPARE);
void WidgetSortMergeInPlace(void **FIRST, void **MIDDLE, void **LAST, Cmp COMPARE, s32 COUNT1, s32 COUNT2, BIt BUFFER, BIt BUFFER_END);
}

static inline s32 is_below(void *LEFT, void *RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

static inline void insertion_sort(void **FIRST, void **LAST) {
  void **I;
  void *WIDGET;
  void **BEFORE;
  void **HOLE;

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

// sorts a range in place. both halves are sorted on their own and merged, through the buffer when it is large enough
extern "C" void WidgetSortInPlace(void **FIRST, void **LAST, BIt BUFFER, BIt BUFFER_END, Cmp COMPARE) {
  s32 COUNT = LAST - FIRST;
  if (COUNT <= 1) {
    return;
  }
  if (COUNT == 2) {
    if (is_below(LAST[-1], *FIRST)) {
      void *HELD = *FIRST;
      *FIRST = LAST[-1];
      LAST[-1] = HELD;
    }
  } else if (COUNT <= 20) {
    insertion_sort(FIRST, LAST);
  } else {
    s32 HALF = COUNT / 2;
    void **MIDDLE = FIRST + HALF;
    if (COUNT <= BUFFER_END.p - BUFFER.p) {
      WidgetSortToBuffer(FIRST, MIDDLE, BUFFER, COMPARE);
      WidgetSortToBuffer(MIDDLE, LAST, BIt(BUFFER + HALF), COMPARE);
      WidgetSortMergeFromBuffer(BUFFER, BIt(BUFFER + HALF), BIt(BUFFER + HALF), BIt(BUFFER + COUNT), FIRST, COMPARE);
    } else {
      WidgetSortInPlace(FIRST, MIDDLE, BUFFER, BUFFER_END, COMPARE);
      WidgetSortInPlace(MIDDLE, LAST, BUFFER, BUFFER_END, COMPARE);
      WidgetSortMergeInPlace(FIRST, MIDDLE, LAST, COMPARE, MIDDLE - FIRST, LAST - MIDDLE, BUFFER, BUFFER_END);
    }
  }
}
