#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/event_functions.h"

#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
#endif

static inline TalkCell *new_cell(void) {
  TalkCell *CELL = (TalkCell *)__nw__FUl(sizeof(TalkCell));
  if (CELL != NULL) {
    CELL->TEXT[0] = 0;
    CELL->CURSOR = CELL->TEXT;
  }
  return CELL;
}

// a window as it is when the scene doesn't say anything else
TalkWindowProc *TalkWindowInit(TalkWindowProc *WINDOW) {
  s32 i;

  WINDOW->W.LINE_HEIGHT = 28;
  WINDOW->W.LINE_COUNT = 4;
  WINDOW->W.FIRST = 0;
  WINDOW->W.LAST = 0;
  WINDOW->W.OFFSET_Y = 0;
  WINDOW->W.STEP = WINDOW->W.LINE_HEIGHT / 4;
  WINDOW->W.SIZE = 0;
  WINDOW->W.FONT = 1;
  WINDOW->W.WIDTH = 400;
  WINDOW->W.HEIGHT = WINDOW->W.LINE_HEIGHT * WINDOW->W.LINE_COUNT;
  WINDOW->W.X = 32;
  WINDOW->W.Y = 32;
  WINDOW->W.ALPHA = 0;
  WINDOW->W.BRIGHTNESS = 0xFF;
  for (i = 0; i < TALK_CELLS; i++) {
    WINDOW->W.CELLS[i] = new_cell();
  }
  return WINDOW;
}
