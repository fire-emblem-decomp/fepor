#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#include "game/proto/widget_functions_apart.h"
#pragma use_lmw_stmw on

#include "game/merge_iter.h"

static inline void *deref(const It &I) { return ItR(I.p,I.v).get(); }

static inline void **copyRemaining(const It &FIRST, const It &LAST, void **RESULT) {
  It END = LAST;
  It BEGIN = FIRST;
  for (; BEGIN.p != END.p; ++RESULT) {
    *RESULT = deref(BEGIN);
    ++BEGIN;
  }
  return RESULT;
}

static inline s32 is_below(void *LEFT, void *RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

extern "C" {
// merges two sorted runs that both lie in the buffer
void **WidgetSortMergeFromBuffer(It FIRST1, It LAST1, It FIRST2, It LAST2, void **RESULT, Cmp COMPARE) {
  for (; FIRST1.p != LAST1.p && FIRST2.p != LAST2.p; ++RESULT) {
    if (is_below(ItR(FIRST2.p, FIRST2.v).get(), ItR(FIRST1.p, FIRST1.v).get())) {
      *RESULT = deref(FIRST2);
      ++FIRST2;
    } else {
      *RESULT = deref(FIRST1);
      ++FIRST1;
    }
  }
  if (FIRST1.p == LAST1.p) {
    return copyRemaining(FIRST2, LAST2, RESULT);
  }
  return copyRemaining(FIRST1, LAST1, RESULT);
}
}
