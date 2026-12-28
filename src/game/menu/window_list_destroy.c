#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/window_list_destroy.h"
#pragma cplusplus on
#include "game/proto/window_list_destroy.h"
#include "game/menu/elem_list.h"
#include "game/bases/bases_work.h"
#include "game/port_late_free.h"
extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif
}
#ifdef __MWERKS__
// the destructors of the list classes, each with its own null check
inline void clear_nodes(ElemList *LIST) {
  if (LIST != NULL) {
    ElemNode *END = &LIST->END;
    ListEraseRange(LIST, ElemIt(END->NEXT), ElemIt(END));
  }
}
inline void destroy_base(ElemList *LIST) { if (LIST != NULL) clear_nodes(LIST); }
inline void destroy_list(ElemList *LIST) { if (LIST != NULL) destroy_base(LIST); }
// the destructor of a process with windows, which lets go of them from the last to the first
extern "C" ElemListObj *WindowListDestroy(ElemListObj *PROCESS, s16 FLAGS) {
  if (PROCESS) {
    while (PROCESS->WINDOWS.COUNT != 0) {
      Elem *WINDOW = PROCESS->WINDOWS.END.PREV->VAL;
      if (WINDOW) {
        if (--WINDOW->REFERENCES == 0) delete WINDOW;
      }
      PROCESS->WINDOWS.erase(ElemIt(PROCESS->WINDOWS.END.PREV));
    }
    destroy_list(&PROCESS->WINDOWS);
    if (FLAGS > 0) __dl__FPv(PROCESS);
  }
  return PROCESS;
}
#else
ElemIt LinkListErase(ElemList *LIST, ElemIt POSITION) {
  ElemNode *NEXT = POSITION.n->NEXT;
  port_bases_erase((LinkList *)LIST, (Link *)POSITION.n);
  return ElemIt(NEXT);
}

PORT_C_ENTRY void port_release_elements(LinkList *LIST) {
  PORT_LATE_FREE_BEGIN();
  while (LIST->COUNT != 0) {
    Link *NODE = LIST->END.PREV;
    Elem *ELEMENT = (Elem *)((LinkPtr *)NODE)->VAL;
    if (ELEMENT != NULL && --ELEMENT->REFERENCES == 0) {
      delete ELEMENT;
    }
    port_bases_erase(LIST, NODE);
  }
  PORT_LATE_FREE_END();
}

// every host caller passes a bases list process, whose list is W.LIST (the native view's 0x34)
extern "C" ElemListObj *WindowListDestroy(ElemListObj *P, s16 FLAGS) {
  port_bases_release(P, FLAGS);
  return P;
}

extern "C" void port_bases_release(void *PROC, s16 FLAGS) {
  BasesListProc *P = (BasesListProc *)PROC;
  if (P != NULL) {
    port_release_elements(&P->W.LIST);
    if (FLAGS > 0) {
      __dl__FPv(P);
    }
  }
}
#endif
