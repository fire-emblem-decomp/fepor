#ifndef GAME_MERGE_ITER_H
#define GAME_MERGE_ITER_H

#include "m2c/m2c_prelude.h"

typedef void *MergeT;

struct TmpVec {
  s32 cap;
  s32 len;
  MergeT *data;
};

#include "game/widget/widget_order.h"

struct ItR;
struct It {
  MergeT *p;
  TmpVec *v;
  MergeT &get() const { return *p; }
  It operator*() { return *this; }
  It &operator=(const MergeT &x) {
    if (p - v->data < v->len) {
      *p = x;
    } else {
      if (p) {
        *p = x;
      }
      v->len++;
    }
    return *this;
  }
  It &operator++() {
    p++;
    return *this;
  }
  ItR operator+(s32 n) const;
#if !defined(__MWERKS__) && !defined(_MSC_VER)
  // msvc returns a record with any constructor through a pointer and sysv only one with its own copy, so gcc needs one for
  // the cast calls that pass an out pointer
  It() {}
  It(const It &O) : p(O.p), v(O.v) {}
#endif
};

struct ItR : It {
  ItR() {}
  ItR(void **POINTER, TmpVec *OWNER) { p = POINTER; v = OWNER; }
  ItR(const It &o) { p = o.p; v = o.v; }
  ItR(const ItR &o) { p = o.p; v = o.v; }
};

inline ItR It::operator+(s32 n) const {
  It t;
  t = *this;
  t.p += n;
  return t;
}

#endif
