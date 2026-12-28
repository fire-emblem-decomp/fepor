#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/proto/arena.h"
#pragma cplusplus on
#pragma force_active off

// the stable sort of the library (std::stable_sort), which sorts the widgets of a layout by their layer
typedef void *T;
#include "game/widget/widget_order.h"
// new memory for as many elements as there was room for, and a vector in it
struct Buf { T *p; s32 n; Buf(const Buf &o) : p(o.p), n(o.n) {} ~Buf() {} };
struct TmpVec;
struct It {
  T *p;
  TmpVec *v;
  It(T *P, TmpVec *V) : p(P), v(V) {}
#if !defined(__MWERKS__) && !defined(_MSC_VER)
  // msvc returns a record with any constructor through a pointer and sysv only one with its own copy, so gcc needs one for
  // the cast calls that pass an out pointer
  It(const It &O) : p(O.p), v(O.v) {}
#endif
};
struct TmpVec {
  s32 cap;
  s32 len;
  T *data;
  TmpVec(s32 n);
  void init(const Buf &b) { data = b.p; cap = b.n; len = 0; }
  It begin() { return It(data, this); }
  It end() { return It(data + cap, this); }
};

extern "C" {
void WidgetSortInsertion(T *FIRST, T *LAST, Cmp COMPARE);
Buf WidgetSortGetBuffer(s32 COUNT);
void WidgetSortInPlace(T *FIRST, T *LAST, It BEGIN, It END, Cmp COMPARE);

inline TmpVec::TmpVec(s32 COUNT) {
  init(WidgetSortGetBuffer(COUNT));
}

// up to this many elements go to the insertion sort
#define FEW_ELEMENTS 20

#pragma push
#pragma force_active on
void SortWidgets(T *FIRST, T *LAST, Cmp COMPARE) {
  s32 COUNT = LAST - FIRST;
  if (COUNT <= 1) return;
  if (COUNT == 2) {
    T LEFT = *FIRST;
    s32 RIGHT_LAYER = WidgetGetLayerIndex(LAST[-1]);
    if (WidgetGetLayerIndex(LEFT) > RIGHT_LAYER) {
      T SWAPPED = *FIRST;
      *FIRST = LAST[-1];
      LAST[-1] = SWAPPED;
    }
    return;
  }
  if (COUNT <= FEW_ELEMENTS) {
    WidgetSortInsertion(FIRST, LAST, COMPARE);
    return;
  }
  {
    TmpVec BUFFER(COUNT);
    T *AT;
    T *END;
    WidgetSortInPlace(FIRST, LAST, BUFFER.begin(), BUFFER.end(), COMPARE);
    // the destructors of the elements, which have none
    for (AT = BUFFER.data, END = BUFFER.data + BUFFER.len; AT < END; AT++) {
    }
    ArenaFreeTagged(BUFFER.data);
  }
}
#pragma pop
}
