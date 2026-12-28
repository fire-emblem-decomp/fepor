#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/proto/Prim2D.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#pragma use_lmw_stmw on
#include "game/bases/string_editor_windows.h"
#include "game/gxcolor.h"

extern "C" {

// -2
extern const f32 lbl_80379910;
#define CURSOR_DEPTH lbl_80379910

#define CURSOR_WIDTH 0x5C
#define CURSOR_HEIGHT 0x1D

static inline s16 half_way(s16 A, s16 B) {
  return (A + B + 1) >> 1;
}

static inline void *window_on_top(BasesListProc *OWNER) {
  if (OWNER->W.LIST.COUNT != 0) {
    return ((LinkPtr *)OWNER->W.LIST.END.PREV)->VAL;
  }
  return 0;
}

// the parameters are int, with s32 they would not share a temporary with the END_Y arithmetic
static inline void line(int X, int Y, int END_X, int END_Y, Win801D2650 *WINDOW, GXColor *COLOR) {
  LineDraw((s16)X, (s16)Y, (s16)END_X, (s16)END_Y, WINDOW->DRAW_FLAGS, COLOR);
}

// draws the red frame around the chosen button while the buttons are on top, V5 of the class. it follows the choice, half the way
// each frame
PORT_C_ENTRY void EditorButtonsDrawCursor(Win801D2650 *WINDOW, BasesListProc *OWNER) {
  s16 TARGET;
  s16 Y;
  s16 X;
  s16 END_X;
  s16 END_Y;
  GXColor COLOR;

  WINDOW->V3(OWNER);
  Win801D2650 *BUTTONS = WINDOW;
  TARGET = BUTTONS->BUTTON * EDITOR_BUTTON_STEP + EDITOR_BUTTON_Y;
  if (BUTTONS->CURSOR.X == -1 && BUTTONS->CURSOR.Y == -1) {
    BUTTONS->CURSOR.X = EDITOR_BUTTON_X;
    BUTTONS->CURSOR.Y = TARGET;
  } else {
    BUTTONS->CURSOR.X = half_way(BUTTONS->CURSOR.X, EDITOR_BUTTON_X);
    BUTTONS->CURSOR.Y = half_way(BUTTONS->CURSOR.Y, TARGET);
  }
  X = BUTTONS->CURSOR.X;
  Y = BUTTONS->CURSOR.Y;
  if (window_on_top(OWNER) == WINDOW) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(CURSOR_DEPTH);
    Gfx2DStateEnd();
    END_X = X + CURSOR_WIDTH;
    END_Y = Y + CURSOR_HEIGHT;
    COLOR.r = 0x9C;
    COLOR.g = 0x2F;
    COLOR.b = 0x12;
    COLOR.a = 0xFF;
    // each edge is two lines thick
    line(X, Y - 1, END_X, Y - 1, WINDOW, &COLOR);
    line(X, END_Y, END_X, END_Y, WINDOW, &COLOR);
    line(X - 1, Y, X - 1, END_Y, WINDOW, &COLOR);
    line(END_X, Y, END_X, END_Y, WINDOW, &COLOR);
    line(X, Y, END_X, Y, WINDOW, &COLOR);
    line(X, END_Y - 1, END_X, END_Y - 1, WINDOW, &COLOR);
    line(X, Y, X, END_Y, WINDOW, &COLOR);
    line(END_X - 1, Y, END_X - 1, END_Y, WINDOW, &COLOR);
  }
}

}

#ifndef __MWERKS__
void Win801D2650::V5(BasesListProc *OWNER) { EditorButtonsDrawCursor(this, OWNER); }
#endif
