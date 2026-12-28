#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/window_list_destroy.h"
#include "game/str_lifecycle.h"
#pragma cplusplus on
#include "game/proto/window_list_destroy.h"
#include "game/menu/ui_constructors.h"

#ifdef __MWERKS__
extern "C" void *__dt__3StrFv(void *STRING, s16 FLAGS);
#endif

// who takes the last reference away deletes the window
static inline void release(void *&HELD) {
  V80299D84 *WINDOW = (V80299D84 *)HELD;
  if (WINDOW != 0) {
    if (--WINDOW->REFERENCES == 0) {
      delete WINDOW;
    }
    HELD = 0;
  }
}

#pragma opt_propagation off
// for the third window the original keeps the null in a register
static inline void release_last(void *&HELD) {
  V80299D84 *WINDOW = (V80299D84 *)HELD;
  V80299D84 *NONE = 0;
  if (WINDOW != 0) {
    if (--WINDOW->REFERENCES == 0) {
      delete WINDOW;
    }
    HELD = NONE;
  }
}

// the end function of the screen where the player enters a text: lets go of its windows and its string
extern "C" void TextEditorEnd(BasesStringEditorProc *PROC) {
  if (PROC != 0) {
    release(PROC->W.WINDOWS[EDITOR_WINDOW_BUTTONS]);
    release(PROC->W.WINDOWS[EDITOR_WINDOW_TEXT]);
    release_last(PROC->W.WINDOWS[EDITOR_WINDOW_KEYBOARD]);
    __dt__3StrFv(&PROC->W.DEFAULT, -1);
#ifdef __MWERKS__
    WindowListDestroy((ElemListObj *)PROC, 0);
#else
    LinkList *LIST = &PROC->W.CHILDREN.LIST;
    while (LIST->COUNT != 0) {
      Link *NODE = LIST->END.PREV;
      release(reinterpret_cast<LinkPtr *>(NODE)->VAL);
      port_bases_erase(LIST, NODE);
    }
#endif
  }
}
