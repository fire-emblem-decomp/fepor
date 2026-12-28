// the child list of the scene objects (WindowFindChild and WindowFind search it back to front): a size word and a circular
// list of nodes holding Obj pointers. Obj is defined by each file. needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_OBJ_LIST_H
#define GAME_OBJ_LIST_H

#include "game/list_link.h"

struct Obj;

typedef LinkVal<Obj *> ObjNode;

struct ObjIter {
  ObjNode *n;
  ObjIter(ObjNode *x) : n(x) {}
  ObjIter &operator--() { n = n->PREV; return *this; }
  Obj *&operator*() const { return n->VAL; }
  bool operator!=(const ObjIter &o) const { return n != o.n; }
};

struct ObjRIter {
  ObjIter cur;
  ObjRIter(ObjIter x) : cur(x) {}
  Obj *&operator*() const { ObjIter tmp(cur); return *--tmp; }
  ObjRIter &operator++() { --cur; return *this; }
  bool operator!=(const ObjRIter &o) const { return cur != o.cur; }
};

struct ObjList : LinkValList<Obj *> {
  ObjIter begin() { return ObjIter(END.NEXT); }
  ObjIter end() { return ObjIter(&END); }
  ObjRIter rbegin() { return ObjRIter(end()); }
  ObjRIter rend() { return ObjRIter(begin()); }
};

#endif
