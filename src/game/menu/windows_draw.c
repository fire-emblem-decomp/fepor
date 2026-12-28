#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/Prim2D.h"
#include "game/menu/windows_hidden.h"
#pragma cplusplus on
#include "game/list_link.h"
#ifndef __MWERKS__
#include "game/menu/ui_constructors.h"
#include "game/gfx/gfx2d_queue.h"
#endif

#ifdef __MWERKS__
struct Window {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4(void *OWNER);  // draws it
  virtual void v5(void *OWNER);  // draws what goes on top
};

typedef LinkVal<Window *> Node;
#endif

extern "C" {

// draws the windows of a process from the bottom to the top, unless it or all of them are hidden
void WindowsDraw(BasesListProc *PROCESS) {
#ifdef __MWERKS__
  Node *NODE;
  Node *END;
  if (lbl_80375D88 <= 0 && PROCESS->W.HIDDEN <= 0) {
    END = (Node *)&PROCESS->W.LIST.END;
    for (NODE = (Node *)PROCESS->W.LIST.END.NEXT; NODE != END; NODE = NODE->NEXT) {
      NODE->VAL->v4(PROCESS);
      NODE->VAL->v5(PROCESS);
    }
  }
#else
  if (lbl_80375D88 <= 0 && PROCESS->W.HIDDEN <= 0) {
    const Link *END = &PROCESS->W.LIST.END;
    for (const Link *NODE = END->NEXT; NODE != END; NODE = NODE->NEXT) {
      // each list node starts with the link and holds a window pointer
      V8029C298 *WINDOW = static_cast<V8029C298 *>(reinterpret_cast<const LinkPtr *>(NODE)->VAL);
      const s16 BEFORE = Gfx2DQueue->nodes;
      WINDOW->V4(PROCESS);
      const s16 AFTER_V4 = Gfx2DQueue->nodes;
      WINDOW->V5(PROCESS);
      port_window_drawn(WINDOW, AFTER_V4 - BEFORE, Gfx2DQueue->nodes - AFTER_V4);
    }
  }
#endif
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
}
