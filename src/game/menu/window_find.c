#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/window_find.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/bases/bases_work.h"
#include "game/menu/ui_constructors.h"

struct ChildIter {
  Link *NODE;
  ChildIter(Link *VALUE) : NODE(VALUE) {}
  ChildIter &operator--() { NODE = NODE->PREV; return *this; }
  V8029C298 *operator*() const {
    return static_cast<V8029C298 *>(reinterpret_cast<LinkPtr *>(NODE)->VAL);
  }
  bool operator!=(const ChildIter &OTHER) const { return NODE != OTHER.NODE; }
};

struct ChildReverseIter {
  ChildIter CURSOR;
  ChildReverseIter(ChildIter VALUE) : CURSOR(VALUE) {}
  V8029C298 *operator*() const { ChildIter ITER(CURSOR); return *--ITER; }
  ChildReverseIter &operator++() { --CURSOR; return *this; }
  bool operator!=(const ChildReverseIter &OTHER) const { return CURSOR != OTHER.CURSOR; }
};

static inline V8029C298 *find_between(ChildReverseIter LAST, ChildReverseIter FIRST, s16 ID, u8 DEEP) {
  V8029C298 *RESULT = 0;
  ChildReverseIter IT = FIRST;
  ChildReverseIter END = LAST;
  while (IT != END) {
    V8029C298 *CHILD = *IT;
    if (ID == CHILD->ID) {
      RESULT = CHILD;
      break;
    }
    if (DEEP) {
      if ((RESULT = CHILD->find_child(ID, DEEP)) != 0) {
        break;
      }
    }
    ++IT;
  }
  return RESULT;
}

static inline V8029C298 *find_in(LinkList &LIST, s16 ID, u8 DEEP) {
  return find_between(ChildReverseIter(ChildIter(LIST.END.NEXT)),
    ChildReverseIter(ChildIter(&LIST.END)), ID, DEEP);
}

// the window of a process with this id, the top one first. DEEP also looks into the windows
extern "C" V8029C298 *WindowFind(BasesListProc *PROCESS, s16 ID, u8 DEEP) {
  return find_in(PROCESS->W.LIST, ID, DEEP);
}

#ifndef __MWERKS__
V8029C298 *V8029C270::find_child(s16 ID, u8 DEEP) {
  return find_in(ELEMENTS, ID, DEEP);
}
#endif
