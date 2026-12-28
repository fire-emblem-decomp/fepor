#include "m2c/m2c_prelude.h"
#pragma cplusplus on

#include "game/menu/ui_constructors.h"
#include "game/bases/bases_work.h"
#include "game/menu/refwin.h"

extern "C" {
void LinkListErase(void *NEXT, void *LIST, void *POSITION);

// takes a window out of a process and lets it go
void WindowRemove(BasesListProc *OWNER, V80299D84 *WINDOW) {
#ifdef __MWERKS__
  void *POSITION;
  void *NEXT;
#endif
  Link *NODE;
  Link *END;

  if (WINDOW != NULL) {
    END = &OWNER->W.LIST.END;
    NODE = END->NEXT;
    while (NODE != END && ((LinkPtr *)NODE)->VAL != WINDOW) {
      NODE = NODE->NEXT;
    }
    if (NODE != END) {
#ifdef __MWERKS__
      POSITION = NODE;
      LinkListErase(&NEXT, &OWNER->W.LIST, &POSITION);
#else
      port_bases_erase(&OWNER->W.LIST, NODE);
#endif
      if (WINDOW != NULL) {
        if (--WINDOW->REFERENCES == 0) {
          delete WINDOW;
        }
      }
    }
  }
}
}
