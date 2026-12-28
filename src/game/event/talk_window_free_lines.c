#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/event_functions.h"

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

// frees the lines of a window
void TalkWindowFreeLines(TalkWindowProc *WINDOW) {
  s32 i;

  for (i = 0; i < TALK_CELLS; i++) {
    __dl__FPv(WINDOW->W.CELLS[i]);
    WINDOW->W.CELLS[i] = NULL;
  }
}
