#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions_apart.h"
#pragma cplusplus on
#include "game/list_link.h"
#include "game/bases/bases_work.h"

#ifdef __MWERKS__
typedef LinkVal<void *> Node;

struct Iter {
  Node *n;
  Iter(Node *NODE) : n(NODE) {}
  Iter(const Iter &OTHER) : n(OTHER.n) {}
  bool operator!=(const Iter &OTHER) const { return n != OTHER.n; }
  bool operator==(const Iter &OTHER) const { return n == OTHER.n; }
  void *const &operator*() const { return n->VAL; }
  Iter &operator++() { n = n->NEXT; return *this; }
};

static inline Iter find(Iter FIRST, Iter LAST, void *const &WINDOW) {
  while (FIRST != LAST && *FIRST != WINDOW) {
    ++FIRST;
  }
  return FIRST;
}

struct List;
extern "C" Iter LinkListErase(List *LIST, Iter POSITION);
extern "C" Iter LinkListInsert(List *LIST, Iter POSITION, void *const &WINDOW);

struct List : LinkValList<void *> {
  Iter end() { return Iter(&END); }
  void erase(Iter POSITION) {
    LinkListErase(this, POSITION);
  }
  void push_back(void *const &WINDOW) { LinkListInsert(this, end(), WINDOW); }
};

#define WINDOWS_OF(PROCESS) ((List *)&(PROCESS)->W.LIST)
#endif
// brings a window to the top, where it is drawn last and takes the input
extern "C" void WindowRaise(BasesListProc *PROCESS, void *WINDOW) {
  if (WINDOW) {
#ifdef __MWERKS__
    Iter END = WINDOWS_OF(PROCESS)->end();
    Iter IT = find(Iter(END.n->NEXT), END, WINDOW);
    if (IT != WINDOWS_OF(PROCESS)->end()) {
      WINDOWS_OF(PROCESS)->erase(IT);
      WINDOWS_OF(PROCESS)->push_back(WINDOW);
    }
#else
    LinkList *LIST = &PROCESS->W.LIST;
    Link *END = &LIST->END;
    Link *NODE = END->NEXT;
    while (NODE != END && ((LinkPtr *)NODE)->VAL != WINDOW) {
      NODE = NODE->NEXT;
    }
    if (NODE != END) {
      port_bases_erase(LIST, NODE);
      port_bases_append(LIST, WINDOW);
    }
#endif
  }
}
