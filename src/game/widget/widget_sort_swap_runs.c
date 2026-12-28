#include "m2c/m2c_prelude.h"
#pragma cplusplus on

inline void *operator new(PORT_SIZE_T, void *DESTINATION) {
  return DESTINATION;
}

typedef void *Element;

typedef struct {
  s32 CAPACITY;
  s32 N;
  Element *BASE;
} Buf;

typedef struct {
  Element *P;
  Buf *B;
} It;

struct Tag { Tag() {} };

struct ReadProxy {
  Element *P;
  Buf *B;
  ReadProxy(Element *POINTER, Buf *OWNER) : P(POINTER), B(OWNER) {}
  operator const Element &() const { return *P; }
};

extern "C" void WidgetSortRotate(Element *FIRST, Element *MIDDLE, Element *LAST, Tag TAG);

static inline void put(It C, const Element *V) {
  if (C.P - C.B->BASE < C.B->N) {
    *C.P = *V;
  } else {
    new (C.P) Element(*V);
    C.B->N++;
  }
}

static inline void writeElement(const It *R, const Element *VALUE) {
  put(*R, VALUE);
}

static inline void store(const It *R, const Element *VALUE) {
  writeElement(R, VALUE);
}

static inline void rotate(Element *F, Element *M, Element *L) {
  Tag T;
  WidgetSortRotate(F, M, L, T);
}

static inline s32 distance(const It *F, const It *L) {
  return L->P - F->P;
}

static inline void copy_to_buffer(Element *F, Element *L, It R, It *RESULT) {
  for (; F != L; F++, R.P++) {
    store(&R, F);
  }
  *RESULT = R;
}

static inline Element *copy(Element *F, Element *L, Element *R) {
  while (F < L) {
    *R++ = *F++;
  }
  return R;
}

static inline Element *copy_backward(Element *F, Element *L, Element *R) {
  while (L > F) {
    *--R = *--L;
  }
  return R;
}

static inline Element get(const It &C) {
  return ReadProxy(C.P, C.B);
}

static inline Element *copy_from_buffer(It F, It L, Element *R) {
  for (; F.P != L.P; F.P++, R++) {
    *R = get(F);
  }
  return R;
}

static inline Element *copy_from_buffer_backward(It F, It L, Element *R) {
  while (L.P != F.P) {
    --L.P;
    *--R = get(L);
  }
  return R;
}

// swaps the two runs FIRST to MIDDLE and MIDDLE to LAST and returns where the second one ends now. the shorter run goes
// through the buffer when it fits
extern "C" Element *WidgetSortSwapRuns(Element *FIRST, Element *MIDDLE, Element *LAST, s32 LEN1, s32 LEN2, It BUF, It BUF_END) {
  s32 SIZE = distance(&BUF, &BUF_END);
  if (LEN1 <= LEN2 && LEN1 <= SIZE) {
    copy_to_buffer(FIRST, MIDDLE, BUF, &BUF_END);
    copy(MIDDLE, LAST, FIRST);
    return copy_from_buffer_backward(BUF, BUF_END, LAST);
  } else if (LEN2 <= SIZE) {
    copy_to_buffer(MIDDLE, LAST, BUF, &BUF_END);
    copy_backward(FIRST, MIDDLE, LAST);
    return copy_from_buffer(BUF, BUF_END, FIRST);
  } else {
    rotate(FIRST, MIDDLE, LAST);
    FIRST += LEN2;
    return FIRST;
  }
}
