#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions_apart.h"
#include "game/system/game_settings.h"
#pragma cplusplus on
#include "game/bases/bases_work.h"

#ifndef __MWERKS__
#include "game/menu/ui_constructors.h"
#else
struct Window {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7(BasesListProc *OWNER);  // input
};

static inline Window *top_window(const BasesListProc *PROCESS) {
  return PROCESS->W.LIST.COUNT ? (Window *)((LinkPtr *)PROCESS->W.LIST.END.PREV)->VAL : 0;
}
#endif

extern "C" {
// the window on top takes the input
void WindowsInput(BasesListProc *PROCESS) {
#ifdef __MWERKS__
  BasesListProc *HOLDER = BASES_LIST_OF(PROCESS);
  if (top_window(HOLDER)) {
    top_window(HOLDER)->v7(PROCESS);
  }
#else
  if (PROCESS->W.LIST.COUNT != 0) {
    // the last list link belongs to a node that holds the focused window
    V8029C298 *WINDOW = static_cast<V8029C298 *>(reinterpret_cast<const LinkPtr *>(PROCESS->W.LIST.END.PREV)->VAL);
    WINDOW->input_with_context(PROCESS);
  }
#endif
}
}
