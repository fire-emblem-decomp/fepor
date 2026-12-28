#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

struct It {
  void **p;
  void *b;
  It(void **P, void *B) : p(P), b(B) {}
  void *&get() const { return *p; }
  void *&operator*() const { It T(p, b); return T.get(); }
  It &operator++() { ++p; return *this; }
  bool operator!=(const It &o) const { return p != o.p; }
  bool operator==(const It &o) const { return p == o.p; }
};

static inline void *&D(const It &T) {
  register const It *ADDRESS = &T;
#ifdef __MWERKS__
  asm { mr ADDRESS, ADDRESS }
#endif
  return T.get();
}

struct Comp {
  bool operator()(void *A, void *B) const { return WidgetGetLayerIndex(B) > WidgetGetLayerIndex(A); }
};

static inline void **copyp(void **FIRST, void **LAST, void **RES) {
  for (; FIRST < LAST; FIRST++, RES++) {
    *RES = *FIRST;
  }
  return RES;
}

static inline void **copyi(It FIRST, It LAST, void **RES) {
  for (; FIRST != LAST; ++FIRST, ++RES) {
    *RES = *FIRST;
  }
  return RES;
}

// merges a run in the buffer with the one behind the place it came from, from the front
extern "C" void **WidgetSortMergeForward(It FIRST1, It LAST1, void **FIRST2, void **LAST2, void **RES, Comp COMP) {
  void **CUR1;
  for (; (CUR1 = FIRST1.p) != LAST1.p && FIRST2 != LAST2; ++RES) {
    if (COMP(*FIRST2, D(It(CUR1, FIRST1.b)))) {
      *RES = *FIRST2;
      ++FIRST2;
    } else {
      *RES = D(It(FIRST1.p, FIRST1.b));
      FIRST1.p = *(void **volatile *)&FIRST1.p + 1;
    }
  }
  if (FIRST1 == LAST1) {
    return copyp(FIRST2, LAST2, RES);
  }
  return copyi(FIRST1, LAST1, RES);
}
