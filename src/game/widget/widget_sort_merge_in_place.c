#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/proto/widget_functions_apart.h"
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#include "game/proto/widget_functions_apart.h"
#include "game/merge_iter.h"
#include <new>
typedef void *Element;
typedef Cmp Tag;

struct Comp;
typedef struct {
  Element p;
} Key;

extern "C" {

Element *WidgetSortSwapRuns(Element *FIRST, Element *MIDDLE, Element *LAST, s32 COUNT1, s32 COUNT2, It BUFFER, It BUFFER_END);
Element *WidgetSortMergeForward(It, It, Element *, Element *, Element *, Comp);

Element *WidgetSortLowerBound(Element *, Element *, Key);
}

typedef Element *(*ForwardMergeView)(It, It, Element *, Element *, Element *, Tag);
typedef Element *(*BackwardMergeView)(Element *, Element *, It, It, Element *, Tag);
typedef Element *(*BoundView)(Element *, Element *, const Element *, Tag);

// the bound search takes the element in a record. eabi passes that by address, a host by value
#ifdef __MWERKS__
#define LOWER_BOUND(FIRST, LAST, VALUE, COMPARE) ((BoundView)WidgetSortLowerBound)(FIRST, LAST, VALUE, COMPARE)
#else
static inline Element *lower_bound(Element *FIRST, Element *LAST, const Element *VALUE) {
  const Key KEY = {*VALUE};
  return WidgetSortLowerBound(FIRST, LAST, KEY);
}
#define LOWER_BOUND(FIRST, LAST, VALUE, COMPARE) lower_bound(FIRST, LAST, VALUE)
#endif

static inline void put(It C, const Element *V) {
  if (C.p - C.v->data < C.v->len) {
    *C.p = *V;
  } else {
    new (C.p) Element(*V);
    C.v->len++;
  }
}

static inline void store(const It *R, const Element *V) {
  put(*R, V);
}

static inline s32 distance(const It *F, const It *L) {
  return L->p - F->p;
}

static inline ItR copy_to_buffer(Element *F, Element *L, It R) {
  for (; F != L; F++, R.p++) {
    store(&R, F);
  }
  return ItR(R);
}

static inline s32 is_below(Element LEFT, Element RIGHT) {
  return WidgetGetLayerIndex(RIGHT) > WidgetGetLayerIndex(LEFT);
}

#pragma push
#pragma opt_common_subs off
// merges two sorted runs in place. when none of them fits into the buffer both are cut in two, the inner parts swap
// places and the two halves are merged on their own
extern "C" void WidgetSortMergeInPlace(Element *FIRST, Element *MIDDLE, Element *LAST, Tag COMPARE, s32 LENGTH1, s32 COUNT2, It BUFFER, It BUFFER_END) {
  s32 COUNT1 = LENGTH1;
  Element *FIRST_CUT;
  Element *SECOND_CUT;
  s32 CUT1;
  s32 CUT2;
  s32 SIZE;

  if (FIRST == MIDDLE || MIDDLE == LAST) {
    return;
  }
  if (COUNT1 + COUNT2 == 2) {
    if (is_below(*MIDDLE, *FIRST)) {
      Element HELD = *FIRST;
      *FIRST = *MIDDLE;
      *MIDDLE = HELD;
    }
    return;
  }
  SIZE = distance(&BUFFER, &BUFFER_END);
  if (COUNT1 <= COUNT2 && COUNT1 <= SIZE) {
    ((ForwardMergeView)WidgetSortMergeForward)(BUFFER, copy_to_buffer(FIRST, MIDDLE, BUFFER), MIDDLE, LAST, FIRST, COMPARE);
  } else if (COUNT2 <= SIZE) {
    ((BackwardMergeView)WidgetSortMergeBackward)(FIRST, MIDDLE, BUFFER, copy_to_buffer(MIDDLE, LAST, BUFFER), LAST, COMPARE);
  } else {
    if (COUNT1 <= COUNT2) {
      CUT2 = COUNT2 / 2;
      SECOND_CUT = MIDDLE + CUT2;
      FIRST_CUT = ((BoundView)WidgetSortUpperBound)(FIRST, MIDDLE, SECOND_CUT, COMPARE);
      CUT1 = FIRST_CUT - FIRST;
    } else {
      CUT1 = COUNT1 / 2;
      FIRST_CUT = FIRST + CUT1;
      SECOND_CUT = LOWER_BOUND(MIDDLE, LAST, FIRST_CUT, COMPARE);
      CUT2 = SECOND_CUT - MIDDLE;
    }
    COUNT1 -= CUT1;
    MIDDLE = WidgetSortSwapRuns(FIRST_CUT, MIDDLE, SECOND_CUT, COUNT1, CUT2, BUFFER, BUFFER_END);
    WidgetSortMergeInPlace(FIRST, FIRST_CUT, MIDDLE, COMPARE, CUT1, CUT2, BUFFER, BUFFER_END);
    WidgetSortMergeInPlace(MIDDLE, SECOND_CUT, LAST, COMPARE, COUNT1, COUNT2 - CUT2, BUFFER, BUFFER_END);
  }
}
#pragma pop
