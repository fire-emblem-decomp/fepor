// the windows a process or another window holds, as the functions that let them go see them (ListWindowDestroy, WindowListDestroy,
// WindowSizeProcDestroy): the last one is before the end node, and each goes when nothing refers to it any more. LinkListErase
// takes out one node and ListEraseRange a range. needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_ELEM_LIST_H
#define GAME_ELEM_LIST_H

#include "game/list_link.h"

PORT_CPP_BEGIN
struct Elem {
  virtual ~Elem();
  s32 REFERENCES;
};

typedef LinkVal<Elem *> ElemNode;
typedef LinkIt<ElemNode> ElemIt;

struct ElemList;

PORT_MW_C_BEGIN
ElemIt LinkListErase(ElemList *LIST, ElemIt POSITION);
#ifdef __MWERKS__
ElemIt ListEraseRange(ElemList *LIST, ElemIt FIRST, ElemIt LAST);
#endif
PORT_MW_C_END

struct ElemList : LinkValList<Elem *> {
  void erase(ElemIt POSITION) { LinkListErase(this, POSITION); }
#ifndef __MWERKS__
  void erase(ElemIt FIRST, ElemIt LAST) {
    while (FIRST.n != LAST.n) {
      FIRST = LinkListErase(this, FIRST);
    }
  }
#endif
};

// a process with the list at the start of its work area, BasesListProc of bases_work.h
struct ElemListObj {
  u8 PAD0[0x34];
  ElemList WINDOWS;
};
PORT_CPP_END

#ifndef __MWERKS__
PORT_C_ENTRY void port_release_elements(LinkList *LIST);
#endif

#endif
