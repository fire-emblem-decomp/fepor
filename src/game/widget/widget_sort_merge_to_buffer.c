#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#include "game/proto/widget_functions_apart.h"
#pragma use_lmw_stmw on
#include "game/merge_iter.h"
#include <new>

struct WriteIt : It {
  WriteIt(MergeT *P, TmpVec *V) { p = P; v = V; }
  WriteIt &operator=(const MergeT &VALUE) {
    if (p - v->data < v->len) {
      *p = VALUE;
    } else {
      new (p) MergeT(VALUE);
      v->len++;
    }
    return *this;
  }
};

static inline s32 is_below(void *LEFT, void *RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

static inline ItR copyRemaining(MergeT *FIRST, MergeT *LAST, It RESULT) {
  for (; FIRST != LAST; ++FIRST, ++RESULT) {
    WriteIt(RESULT.p, RESULT.v) = *FIRST;
  }
  return ItR(RESULT);
}

// merges two sorted runs into the buffer
extern "C" ItR WidgetSortMergeToBuffer(MergeT *FIRST1, MergeT *LAST1, MergeT *FIRST2, MergeT *LAST2, It RESULT, Cmp CMP) {
  for (; FIRST1 != LAST1 && FIRST2 != LAST2; ++RESULT) {
    if (is_below(*FIRST2, *FIRST1)) {
      WriteIt(RESULT.p, RESULT.v) = *FIRST2;
      ++FIRST2;
    } else {
      WriteIt(RESULT.p, RESULT.v) = *FIRST1;
      ++FIRST1;
    }
  }
  if (FIRST1 == LAST1) {
    return copyRemaining(FIRST2, LAST2, RESULT);
  }
  return copyRemaining(FIRST1, LAST1, RESULT);
}
