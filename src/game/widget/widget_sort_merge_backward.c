// built by a constructor so only one copy is on the stack
#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

struct It {
  void **p;
  s32 x;
  It() {}
  It(void **pp, s32 xx) : p(pp), x(xx) {}
  void *&d() { return *p; }
  It &operator--() { --p; return *this; }
  It &operator++() { ++p; return *this; }
};

static inline void *&operator*(It t) { return *t.p; }
static inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
static inline bool operator!=(const It &a, const It &b) { return a.p != b.p; }

static inline bool is_below(void *LEFT, void *RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

static inline void **copy_backward(It FIRST, It LAST, void **RESULT) {
  while (LAST != FIRST) {
    *--RESULT = *--LAST;
  }
  return RESULT;
}

static inline void **copy_backward(void **FIRST, void **LAST, void **RESULT) {
  while (LAST > FIRST) {
    *--RESULT = *--LAST;
  }
  return RESULT;
}

#pragma push
#pragma opt_propagation off
// merges a run with the one in the buffer that belongs behind it, from the back
extern "C" void **WidgetSortMergeBackward(void **FIRST1, void **LAST1, It FIRST2, It LAST2, void **RESULT) {
  if (FIRST1 == LAST1) {
    return copy_backward(FIRST2, LAST2, RESULT);
  }
  if (FIRST2 == LAST2) {
    return copy_backward(FIRST1, LAST1, RESULT);
  }
  --LAST1;
  --LAST2;
  for (;;) {
    if (is_below(*LAST2, *LAST1)) {
      *--RESULT = *LAST1;
      if (FIRST1 == LAST1) {
        return copy_backward(FIRST2, ++LAST2, RESULT);
      }
      --LAST1;
    } else {
      *--RESULT = It(LAST2.p, LAST2.x).d();
      if (FIRST2.p == LAST2.p) {
        return copy_backward(FIRST1, ++LAST1, RESULT);
      }
      LAST2.p = (*(void ** volatile *)&LAST2.p) - 1;
    }
  }
}
#pragma pop
